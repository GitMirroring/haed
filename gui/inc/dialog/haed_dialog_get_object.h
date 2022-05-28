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

#ifndef HAED_DIALOG_GET_OBJECT
#define HAED_DIALOG_GET_OBJECT

#pragma once

#include "includes.h"

//dont remove, used when creating an object!
void haed_get_object_from_selection_object_select(GtkWidget *widget,gpointer data);

/**
	For use in main thread
*/
void haed_dialog_get_object_from_selection_dialog(int (*user_function)(EksParent *, void *user_data), void *user_data);

/**
	For use in other thread
*/
EksParent *haed_dialog_get_object_from_selection(GtkWidget *parent);

#endif
