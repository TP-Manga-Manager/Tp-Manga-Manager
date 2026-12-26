#include "ConsoleService.h"
#include <iostream>

#ifdef _WIN32
#ifndef _WIN32_WINNT
#define _WIN32_WINNT 0x0600
#endif
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#else
#include <sys/ioctl.h>
#include <unistd.h>
#include <cstdlib>
#endif

using namespace std;

int ConsoleService::largeur()
{
#ifdef _WIN32
    CONSOLE_SCREEN_BUFFER_INFO info{};
    if (GetConsoleScreenBufferInfo(GetStdHandle(STD_OUTPUT_HANDLE), &info))
        return info.srWindow.Right - info.srWindow.Left + 1;
#else
    struct winsize ws{};
    if (ioctl(STDOUT_FILENO, TIOCGWINSZ, &ws) == 0 && ws.ws_col > 0)
        return ws.ws_col;
#endif
    return 80; // Repli lisible si dimensions non disponibles.
}

int ConsoleService::hauteur()
{
#ifdef _WIN32
    CONSOLE_SCREEN_BUFFER_INFO info{};
    if (GetConsoleScreenBufferInfo(GetStdHandle(STD_OUTPUT_HANDLE), &info))
        return info.srWindow.Bottom - info.srWindow.Top + 1;
#else
    struct winsize ws{};
    if (ioctl(STDOUT_FILENO, TIOCGWINSZ, &ws) == 0 && ws.ws_row > 0)
        return ws.ws_row;
#endif
    return 24;
}

void ConsoleService::dimensions()
{
    cout << "Dimensions du terminal : environ " << largeur()
         << " colonnes x " << hauteur() << " lignes.\n";
}

static void aideTerminal()
{
    cout << "Le plein ecran est gere par le terminal ou son application hote.\n"
         << "Dans VS Code, la touche F11 bascule la fenetre de VS Code.\n"
         << "Appuyez de nouveau sur F11 pour revenir.\n"
         << "Le catalogue en memoire est conserve.\n";
}

void ConsoleService::basculerPleinEcran()
{
#ifdef _WIN32
    // Le mode historique de conhost peut etre indisponible dans VS Code
    // ou Windows Terminal. On ne pretend pas avoir change le mode en cas d'echec.
    DWORD mode = 0;
    if (GetConsoleDisplayMode(&mode))
    {
        HANDLE sortie = GetStdHandle(STD_OUTPUT_HANDLE);
        COORD dimensions{};
        DWORD cible = (mode & CONSOLE_FULLSCREEN) ? CONSOLE_WINDOWED_MODE
                                                   : CONSOLE_FULLSCREEN_MODE;
        if (SetConsoleDisplayMode(sortie, cible, &dimensions))
        {
            cout << "Basculement du mode console effectue.\n";
            ConsoleService::dimensions();
            return;
        }
    }
#endif
    aideTerminal();
}

void ConsoleService::modeFenetre()
{
#ifdef _WIN32
    DWORD mode = 0;
    if (GetConsoleDisplayMode(&mode) && (mode & CONSOLE_FULLSCREEN))
    {
        COORD dimensions{};
        if (SetConsoleDisplayMode(GetStdHandle(STD_OUTPUT_HANDLE),
                                  CONSOLE_WINDOWED_MODE, &dimensions))
        {
            cout << "Retour au mode fenetre de la console.\n";
            return;
        }
    }
#endif
    aideTerminal();
}

void ConsoleService::effacer()
{
    // Effacer seulement l'affichage d'un vrai terminal, jamais le catalogue.
#ifdef _WIN32
    HANDLE sortie = GetStdHandle(STD_OUTPUT_HANDLE);
    DWORD mode;
    if (GetConsoleMode(sortie, &mode))
    {
        if (SetConsoleMode(sortie, mode | ENABLE_VIRTUAL_TERMINAL_PROCESSING))
        {
            cout << "\033[2J\033[H" << flush;
            return;
        }

        // Repli du mode classique : effacer uniquement la zone visible.
        CONSOLE_SCREEN_BUFFER_INFO info{};
        if (GetConsoleScreenBufferInfo(sortie, &info))
        {
            DWORD ecrits;
            for (SHORT y = info.srWindow.Top; y <= info.srWindow.Bottom; ++y)
            {
                COORD pos{info.srWindow.Left, y};
                DWORD n = info.srWindow.Right - info.srWindow.Left + 1;
                FillConsoleOutputCharacterW(sortie, L' ', n, pos, &ecrits);
                FillConsoleOutputAttribute(sortie, info.wAttributes, n, pos, &ecrits);
            }
            SetConsoleCursorPosition(sortie, COORD{info.srWindow.Left, info.srWindow.Top});
            return;
        }
    }
#else
    const char* term = getenv("TERM");
    if (isatty(STDOUT_FILENO) && term && string(term) != "dumb")
    {
        cout << "\033[2J\033[H" << flush;
        return;
    }
#endif
    // Sortie redirigee ou terminal incompatible : separateur texte.
    cout << "\n----------------------------------------\n";
}
