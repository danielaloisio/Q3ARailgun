/*
===========================================================================
Copyright (C) 1999-2005 Id Software, Inc.

This file is part of Quake III Arena source code.

Quake III Arena source code is free software; you can redistribute it
and/or modify it under the terms of the GNU General Public License as
published by the Free Software Foundation; either version 2 of the License,
or (at your option) any later version.

Quake III Arena source code is distributed in the hope that it will be
useful, but WITHOUT ANY WARRANTY; without even the implied warranty of
MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
GNU General Public License for more details.

You should have received a copy of the GNU General Public License
along with Foobar; if not, write to the Free Software
Foundation, Inc., 51 Franklin St, Fifth Floor, Boston, MA  02110-1301  USA
===========================================================================
*/
/*
** WIN_SDL.C
**
** Glue between win_main.c and the SDL2 backend (sdl/sdl_glimp.c, sdl/sdl_snd.c).
** Replaces win_wndproc.c, win_input.c, win_glimp.c and win_snd.c, which are
** not built in the SDL port: SDL owns the game window, input and audio.
*/

#include "../client/client.h"
#include "win_local.h"

WinVars_t	g_wv;

/* win_main.c publishes this as the "win_wndproc" cvar; the SDL window has its
   own window procedure, so this is only used for windows we don't own. */
LONG WINAPI MainWndProc( HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam )
{
	return DefWindowProc( hWnd, uMsg, wParam, lParam );
}
