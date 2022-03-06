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

#ifndef HAED_DIALOG_SELECT_MOVEMENT
#define HAED_DIALOG_SELECT_MOVEMENT

#pragma once

#include "includes.h"

typedef enum Haed_movement_type
{
	HAED_MOVEMENT_TYPE_NONE,
	HAED_MOVEMENT_TYPE_STOPPED,
	HAED_MOVEMENT_TYPE_ALL_DIRECTIONS,
	HAED_MOVEMENT_TYPE_LENGTH
}Haed_movement_type;

void haed_dialog_select_movement_active_object(int (*user_function)(int, void*), void *user_data);

#endif
