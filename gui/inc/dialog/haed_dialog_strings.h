/**
	Haed a free program maker and generator
	Copyright (C) 2018  Florian Evaldsson

	This program is free software: you can redistribute it and/or modify
	it under the terms of the GNU General Public License as published by
	the Free Software Foundation, either version 3 of the License, or
	(at your option) any later version.

	This program is distributed in the hope that it will be useful,
	but WITHOUT ANY WARRANTY; without even the implied warranty of
	MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
	GNU General Public License for more details.

	You should have received a copy of the GNU General Public License
	along with this program.  If not, see <https://www.gnu.org/licenses/>.
*/

#ifndef HAED_DIALOG_STRINGS
#define HAED_DIALOG_STRINGS

#pragma once

#include "includes.h"

/**
	Header for the selection windows
*/

/*char *haed_compare_dialog(void);*/

/**
	For use in main thread
*/
void haed_dialog_enter_code_dialog(int user_function(const char*, void *user_data), void *user_data);

/**
	For use in other thread
*/
const char *haed_dialog_enter_code(GtkWidget *parent);

/**
	For use in main thread
*/
void haed_window_compare_field_dialog(char **operator, int user_function(const char*, void *user_data), void *user_data);

/**
	For use in other thread
*/
const char *haed_window_compare_field(GtkWidget *parent,char **operator);

#endif
