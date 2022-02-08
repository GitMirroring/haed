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
#include "includes.h"

//==========================Get Number=======================

static GtkWidget *levelDropDown=NULL;

static void _haed_pick_level_dialog_responce(GtkDialog *dialog,int response_id, gpointer user_data)
{
	int (*user_function)(const char *str)=user_data;

	if(response_id==GTK_RESPONSE_YES)
	{
		char *outstr=gtk_combo_box_text_get_active_text(GTK_COMBO_BOX_TEXT(levelDropDown));
		
		user_function(outstr);
	}
	else
	{
		b_error_message("Could not get level!\n");
		user_function(NULL);
	}
	
	gtk_window_destroy(GTK_WINDOW(dialog));
}

void haed_pick_level_dialog(int (*user_function)(const char *str))
{
	GtkWidget *pickLevelWindow;
	GtkWidget *pickLevelGrid;
	
	GtkWidget *pickLevelInfo;
	
	pickLevelWindow = gtk_dialog_new();
	g_signal_connect(pickLevelWindow, "response",G_CALLBACK (_haed_pick_level_dialog_responce), NULL);
	g_signal_connect (GTK_WIDGET (pickLevelWindow), "destroy",G_CALLBACK (gtk_window_destroy), NULL);
	
	gtk_dialog_add_button(GTK_DIALOG(pickLevelWindow),_("Ok"),GTK_RESPONSE_YES);
	gtk_dialog_add_button(GTK_DIALOG(pickLevelWindow),_("Cancel"),GTK_RESPONSE_NO);
		pickLevelGrid=gtk_dialog_get_content_area(GTK_DIALOG(pickLevelWindow));
			
			//SET SPEED
			pickLevelInfo=gtk_label_new("Select a level from the list!");
			gtk_box_append(GTK_BOX(pickLevelGrid),pickLevelInfo);
	
			levelDropDown=gtk_combo_box_text_new();
				
				EksParent *levelsparent=eks_parent_get_child_from_name(GLOBAL_HAED_INFORMATION.firstProgram->program,"levels");
				
				eks_parent_foreach_child_start(levelsparent,looplevel)
				{
					char *thestring=eks_parent_get_string(looplevel);
					
					gtk_combo_box_text_append(GTK_COMBO_BOX_TEXT(levelDropDown),NULL,thestring);
					
					free(thestring);
				
				}eks_parent_foreach_child_end(levelsparent,looplevel);
		
				gtk_combo_box_set_active(GTK_COMBO_BOX(levelDropDown),0);
			gtk_box_append(GTK_BOX(pickLevelGrid),levelDropDown);

	gtk_widget_show(pickLevelWindow);
}
