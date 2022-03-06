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

//==========================SELECT MOVEMENT TYPE=======================

static void SelectMovementActiveOBject_SELECT(GtkWidget *widget,gpointer data)
{
	GtkWidget *dialog=g_object_get_data(widget,"dialog");

	gtk_dialog_response(GTK_DIALOG(dialog),(intptr_t)data);
}

static void _haed_dialog_select_movement_active_object_responce(GtkDialog *dialog,int response_id, gpointer user_data)
{
	int (*user_function)(int,void*)=user_data;
	void *u_data=g_object_get_data(dialog,"ud");

	if(user_function)
	{
		user_function(response_id,u_data);
	}
	else
	{
		b_tm("User function not defined!");
	}
	
	gtk_window_destroy(GTK_WINDOW(dialog));
}

void haed_dialog_select_movement_active_object(int (*user_function)(int, void *user_data), void *user_data)
{
	GtkWidget *dialogBox;
	GtkWidget *MovAllButton;
	
	GtkWidget *StopButton;
	
	//define the window
	GtkWidget *SelectMovementDialogWindow=gtk_dialog_new();
	g_object_set_data(SelectMovementDialogWindow,"ud",user_data);
	g_signal_connect(SelectMovementDialogWindow, "response",G_CALLBACK (_haed_dialog_select_movement_active_object_responce), user_function);
	g_signal_connect (SelectMovementDialogWindow, "destroy",G_CALLBACK (gtk_window_destroy), NULL); //will destroy when its box is destroyed
	gtk_dialog_add_button(GTK_DIALOG(SelectMovementDialogWindow),_("Cancel"),GTK_RESPONSE_NO);
	
	dialogBox=gtk_dialog_get_content_area(GTK_DIALOG(SelectMovementDialogWindow));
	
	//containments
	MovAllButton=gtk_button_new();
		g_object_set_data(MovAllButton,"dialog",SelectMovementDialogWindow);
		g_signal_connect (MovAllButton, "clicked",G_CALLBACK (SelectMovementActiveOBject_SELECT), (void*)HAED_MOVEMENT_TYPE_ALL_DIRECTIONS);
		gtk_button_set_child(GTK_BUTTON(MovAllButton),gtk_image_new_from_file("./images/level_editor/all_directions.png"));
	gtk_box_append(GTK_BOX(dialogBox),MovAllButton);
	
	StopButton=gtk_button_new();
		g_object_set_data(StopButton,"dialog",SelectMovementDialogWindow);
		g_signal_connect (StopButton, "clicked",G_CALLBACK (SelectMovementActiveOBject_SELECT), (void*)HAED_MOVEMENT_TYPE_STOPPED);
		gtk_button_set_child(GTK_BUTTON(StopButton),gtk_image_new_from_file("./images/level_editor/stop.png"));
	gtk_box_append(GTK_BOX(dialogBox),StopButton);
	
	//show the dialog
	gtk_widget_show(SelectMovementDialogWindow);
}
