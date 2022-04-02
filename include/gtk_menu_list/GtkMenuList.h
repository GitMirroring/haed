/**
	The MIT License (MIT)

	Copyright (c) 2019 Florian Evaldsson <florian.evaldsson@telia.com>

	Permission is hereby granted, free of charge, to any person obtaining a copy
	of this software and associated documentation files (the "Software"), to deal
	in the Software without restriction, including without limitation the rights
	to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
	copies of the Software, and to permit persons to whom the Software is
	furnished to do so, subject to the following conditions:

	The above copyright notice and this permission notice shall be included in
	all copies or substantial portions of the Software.

	THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
	IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
	FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
	AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
	LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
	OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN
	THE SOFTWARE. 
*/
#pragma once

#ifndef GTK_MENU_LIST
#define GTK_MENU_LIST

typedef struct GtkMenuListInner
{
	/*
	item is with mnemonic
	*/
	const char *item;
	void (*function)(GSimpleAction *simple,GVariant *parameter, gpointer user_data);
	void *data;
	struct GtkMenuListInner *innerList;
	int innerListAmount;
	
}GtkMenuListInner;

char *g_menu_create_function_return_detailed_action(GtkApplication *app, void (*function)(GSimpleAction *simple,GVariant *parameter, gpointer user_data), void *function_user_data);
GMenuItem *g_menu_new_with_function(GtkApplication *app, const char *content, void (*function)(GSimpleAction *simple,GVariant *parameter, gpointer user_data), void *function_user_data);
GMenu *gtk_menu_new_from_list(GtkApplication *app, GtkMenuListInner *list,int size);

#endif
