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
#pragma once

#include "includes.h"

#ifndef PGD_TRIGGER_LEXCA_BUFFER
#define PGD_TRIGGER_LEXCA_BUFFER

typedef struct Pgd_trigger_lexca_buffer_node
{
	char *obj;
	LexcaStrType type;
	size_t index;
}Pgd_trigger_lexca_buffer_node;

GArray *pgd_trigger_lexca_buffer_create(const char *c_code);
int pgd_trigger_lexca_buffer_print(GArray *obj);
int pgd_trigger_lexca_buffer_get_object_from_pos(GArray *obj, int object_pos);
int pgd_trigger_lexca_buffer_compare(GArray *obj1,GArray *obj2);

#endif
