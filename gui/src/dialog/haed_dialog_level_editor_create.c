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

typedef enum Create_object_type
{
	CREATE_OBJECT_TYPE_ACTIVE_OBJECT,
	CREATE_OBJECT_TYPE_BACKDROP,
	CREATE_OBJECT_TYPE_TEXT,
	CREATE_OBJECT_TYPE_LENGTH
}Create_object_type;

static void _haed_dialog_level_editor_create_responce(GtkDialog *dialog,int response_id, gpointer user_data)
{
	switch(response_id)
	{
	case CREATE_OBJECT_TYPE_ACTIVE_OBJECT:
		b_tm("got here");
		haed_draw_active_object_frame_editor(GTK_WIDGET(dialog),NULL);
		break;
	case CREATE_OBJECT_TYPE_BACKDROP:
	case CREATE_OBJECT_TYPE_TEXT:
		b_tm("Not made yet!");
		break;
	default:
		b_warning_message("Could not get object!\n");
		break;
	}
	
	gtk_window_destroy(GTK_WINDOW(dialog));
}

/**
	Select object to create
	
	@param widget 
		the parent button on which the user clicked on to get here
	@param data
		NULL
*/
void haed_dialog_level_editor_create(GtkWidget *widget,gpointer data)
{
	GtkWidget *dialogBox;
	GtkWidget *grid;
	GtkWidget *button;
	
	//define the window
	GtkWidget *newobjectdialog=gtk_dialog_new();
	g_signal_connect(newobjectdialog, "response",G_CALLBACK (_haed_dialog_level_editor_create_responce), NULL);
/*	printf("TOPLEVEL:: %p %p\n",GTK_WINDOW(gtk_widget_get_toplevel(newobjectdialog)),GTK_WINDOW(gtk_widget_get_toplevel(widget)));*/
	GtkWidget *newobjectdialog_root=(GtkWidget*)gtk_widget_get_root(newobjectdialog);
/*	GtkWidget *widget_root=(GtkWidget*)gtk_widget_get_root(widget);*/
	
	gtk_window_set_transient_for(GTK_WINDOW(newobjectdialog_root),GTK_WINDOW(GLOBAL_MAIN_WINDOW));
	
	g_signal_connect (newobjectdialog, "destroy",G_CALLBACK (gtk_window_destroy), NULL); //will destroy when its box is destroyed
	gtk_dialog_add_button(GTK_DIALOG(newobjectdialog),_("_Cancel"),GTK_RESPONSE_NO);
	
	dialogBox=gtk_dialog_get_content_area(GTK_DIALOG(newobjectdialog));
	
	grid=gtk_grid_new();
	
	//containments
	button=gtk_button_new();
		gtk_dialog_set_responce_widget(GTK_DIALOG(newobjectdialog),button,(void*)(intptr_t)CREATE_OBJECT_TYPE_ACTIVE_OBJECT); //active object
		gtk_button_set_child(GTK_BUTTON(button),gtk_image_new_from_file("./images/level_editor/active_objects.png"));
	gtk_box_append(GTK_BOX(dialogBox),button);
	
	button=gtk_button_new();
		gtk_dialog_set_responce_widget(GTK_DIALOG(newobjectdialog),button,(void*)(intptr_t)CREATE_OBJECT_TYPE_BACKDROP); //backdrop
		gtk_button_set_child(GTK_BUTTON(button),gtk_image_new_from_file("./images/level_editor/backdrop.png"));
	gtk_box_append(GTK_BOX(dialogBox),button);
	
	button=gtk_button_new();
		gtk_dialog_set_responce_widget(GTK_DIALOG(newobjectdialog),button,(void*)(intptr_t)CREATE_OBJECT_TYPE_TEXT); //text
		gtk_button_set_child(GTK_BUTTON(button),gtk_image_new_from_file("./images/level_editor/text.png"));
	gtk_box_append(GTK_BOX(dialogBox),button);
/*	gtk_grid_attach(GTK_GRID(GLOBAL_MAIN_STORYBOARD),button,1,5,1,1);*/
	
	gtk_box_append(GTK_BOX(dialogBox),grid);
	
	//show the dialog
	gtk_widget_show(newobjectdialog);
}
