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
#include <gtk/gtk.h>
#include <stdio.h>
#include <stdlib.h>

#include "GtkMenuList.h"

_Atomic static int _func_id=0;

char *g_menu_create_function_return_detailed_action(GtkApplication *app, void (*function)(GSimpleAction *simple,GVariant *parameter, gpointer user_data), void *function_user_data)
{
	char *item_function=NULL;
	//if there is a function
	if(function)
	{
		g_autofree char *action_name=NULL;
	
		asprintf(&action_name,"__a_%d",_func_id);
		asprintf(&item_function,"app.%s",action_name);
		GSimpleAction *action = g_simple_action_new(action_name, NULL );
		g_action_map_add_action( G_ACTION_MAP( app ), G_ACTION( action ) );
		
		_func_id++;
		
		g_signal_connect(action, "activate",G_CALLBACK(function),function_user_data);
	}
	
	return item_function;
}

GMenuItem *g_menu_new_with_function(GtkApplication *app, const char *content, void (*function)(GSimpleAction *simple,GVariant *parameter, gpointer user_data), void *function_user_data)
{
	g_autofree char *item_function=g_menu_create_function_return_detailed_action(app,function,function_user_data);
	
	return g_menu_item_new(content,item_function);
}

GMenu *gtk_menu_new_from_list(GtkApplication *app, GtkMenuListInner *list,int size)
{
	GMenu *returnMenu=g_menu_new();
	
	for(int i=0;i<size;i++)
	{
		if(list[i].item!=NULL)
		{
/*			g_autofree char *action_name=NULL;*/
/*			g_autofree char *item_function=NULL;*/
/*			//if there is a function*/
/*			if(list[i].function!=NULL)*/
/*			{*/
/*				asprintf(&action_name,"__a_%d",_func_id);*/
/*				asprintf(&item_function,"app.%s",action_name);*/
/*				GSimpleAction *action = g_simple_action_new (action_name, NULL );*/
/*				g_action_map_add_action ( G_ACTION_MAP ( app ), G_ACTION ( action ) );*/
/*				*/
/*				_func_id++;*/
/*				*/
/*				g_signal_connect(action, "activate",G_CALLBACK (list[i].function),list[i].data);*/
/*			}*/
/*			*/
/*			GMenuItem *items=g_menu_item_new(list[i].item,item_function);*/
			GMenuItem *items=g_menu_new_with_function(app,list[i].item,list[i].function,list[i].data);
			
			if(list[i].innerList!=NULL)
			{
				//printf("WAS HERE!\n");
				GMenu *inner_menu=gtk_menu_new_from_list(app,list[i].innerList, list[i].innerListAmount);
				
				g_menu_item_set_submenu(G_MENU_ITEM(items),G_MENU_MODEL(inner_menu));
			}
			
			g_menu_append_item(G_MENU(returnMenu), items);
		}
	}
	
	return returnMenu;
}
