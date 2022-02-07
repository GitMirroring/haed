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

void haed_top_menu_init(void)
{

	//MENU
	GMenu *main_menu_model= g_menu_new();
		GMenu *haedFileMenu = g_menu_new();
		//FILE AND SUBMENUS
		GMenuItem *fileMenuItem = g_menu_item_new("_File",NULL);
	
			//GtkToolButton *item = gtk_tool_button_new (NULL, “_New”);

			//gtk_tool_button_set_icon_name (GTK_TOOL_BUTTON (item), “new”);
			
			GSimpleAction *act_new = g_simple_action_new ( "new", NULL );
			g_action_map_add_action ( G_ACTION_MAP ( GLOBAL_APP ), G_ACTION ( act_new ) );
			g_signal_connect (act_new, "activate",G_CALLBACK (haed_new_program), NULL);
			
			GMenuItem *documentNewMenuItem = g_menu_item_new(_("_New"),"app.new");
			//gtk_menu_set_reserve_toggle_size (GTK_MENU(documentNewMenuItem),0);
			/*g_object_new (GTK_TYPE_MENU_ITEM,
			"use-underline", TRUE,
			"label", "_New",
			NULL);*/
/*			GtkWidget *hbox = gtk_box_new( GTK_ORIENTATION_HORIZONTAL, 0 );*/
	
			
			//gtk_container_remove(documentNewMenuItem,(GtkWidget*)(gtk_container_get_children(GTK_CONTAINER(documentNewMenuItem))->data));
/*			gtk_container_add( GTK_CONTAINER(documentNewMenuItem), hbox );*/
	
/*			GtkWidget *image = gtk_image_new_from_icon_name( "document-new");*/
			//Fill image here
/*			gtk_box_append( GTK_BOX( hbox ), image);*/
/*			*/
/*			GtkWidget *label = gtk_label_new_with_mnemonic(_("_New"));*/
			//gtk_entry_set_icon_from_icon_name (GTK_ENTRY(label),GTK_ENTRY_ICON_PRIMARY,"document-new");
			
/*			gtk_box_append( GTK_BOX( hbox ), label);*/
			
			/*
			gtk_widget_set_hexpand(hbox,1);
			gtk_widget_set_hexpand(gtk_widget_get_parent (documentNewMenuItem),0);
			gtk_widget_set_hexpand(gtk_widget_get_parent (hbox),0);
			gtk_widget_set_margin_left(hbox,0);
			gtk_widget_set_margin_left(documentNewMenuItem,0);
			*/
			//gtk_grid_attach( GTK_BOX( (GtkWidget*)(gtk_container_get_children(GTK_CONTAINER(documentNewMenuItem))->data) ), label, FALSE, FALSE, 2 );
			
			//GtkWidget *cimage=gtk_image_new_from_pixbuf(gdk_pixbuf_new_from_file("gtk-new",NULL));
			//gtk_container_add((GtkContainer*)documentNewMenuItem,cimage);
			//gtk_widget_show(cimage);
			
			
			//GtkWidget *child = gtk_bin_get_child (GTK_BIN (documentNewMenuItem));
			//gtk_label_set_markup (GTK_LABEL (child), "<img src=\"open\"/><i>new label</i> with <b>markup</b>");
			//gtk_misc_set_padding(GTK_MISC(child),0,0);
			//gtk_misc_set_alignment(GTK_MISC(child),0,0);
			
			//gtk_image_set_from_icon_name(GTK_IMAGE(child), "document-new",GTK_ICON_SIZE_MENU);
			//gtk_accel_label_set_accel (GTK_ACCEL_LABEL (child), GDK_KEY_1, 0);
			
			g_menu_append_item(G_MENU(haedFileMenu), documentNewMenuItem);
			
			GSimpleAction *act_open = g_simple_action_new ( "open", NULL );
			g_action_map_add_action ( G_ACTION_MAP ( GLOBAL_APP ), G_ACTION ( act_open ) );
			g_signal_connect (act_open, "activate",G_CALLBACK (haed_load_program), NULL);
			GMenuItem *openMenuItem = g_menu_item_new(_("_Open"), "app.open");
			//gdk_window_set_icon_name(gtk_widget_get_window (gtk_bin_get_child(GTK_BIN(openMenuItem))),"document-new");
			g_menu_append_item(G_MENU(haedFileMenu), openMenuItem);
			
			//g_menu_append_item(G_MENU(haedFileMenu), gtk_separator_menu_item_new());
			
			GSimpleAction *act_save = g_simple_action_new ( "save", NULL );
			g_action_map_add_action ( G_ACTION_MAP ( GLOBAL_APP ), G_ACTION ( act_save ) );
			g_signal_connect (act_save, "activate",G_CALLBACK (haed_gui_save), NULL);
			GMenuItem *saveMenuItem = g_menu_item_new(_("_Save"), "app.save");
			g_menu_append_item(G_MENU(haedFileMenu), saveMenuItem);
				
			GSimpleAction *act_save_as = g_simple_action_new ( "save_as", NULL );
			g_action_map_add_action ( G_ACTION_MAP ( GLOBAL_APP ), G_ACTION ( act_save_as ) );
			g_signal_connect (act_save_as, "activate",G_CALLBACK (haed_gui_save_as), NULL);
			GMenuItem *saveAsMenuItem = g_menu_item_new("Save _As","app.save_as");
			g_menu_append_item(G_MENU(haedFileMenu), saveAsMenuItem);
			
			GMenuItem *produceMenuItem = g_menu_item_new("Produce project",NULL);
			g_menu_append_item(G_MENU(haedFileMenu), produceMenuItem);
				
			GMenuItem *preferencesMenuItem = g_menu_item_new("Preferences",NULL);
			g_menu_append_item(G_MENU(haedFileMenu), preferencesMenuItem);
			
			GMenuItem *quitMenuItem = g_menu_item_new("_Quit",NULL);
			g_menu_append_item(G_MENU(haedFileMenu), quitMenuItem);
				
		g_menu_item_set_submenu(G_MENU_ITEM(fileMenuItem), G_MENU_MODEL(haedFileMenu));
		g_menu_append_item(G_MENU(main_menu_model), fileMenuItem);
		
		GMenu *editMenu = g_menu_new();
		GMenuItem *editMenuItem = g_menu_item_new("Edit",NULL);
				
			GMenuItem *undoMenuItem = g_menu_item_new("_Undo",NULL);
			g_menu_append_item(G_MENU(editMenu), undoMenuItem);
				
			GMenuItem *redoMenuItem = g_menu_item_new("_Redo",NULL);
			g_menu_append_item(G_MENU(editMenu), redoMenuItem);
			
			GMenuItem *cutMenuItem = g_menu_item_new("_Cut",NULL);
			g_menu_append_item(G_MENU(editMenu), cutMenuItem);
				
			GMenuItem *copyMenuItem = g_menu_item_new("C_opy",NULL);
			g_menu_append_item(G_MENU(editMenu), copyMenuItem);
				
			GMenuItem *pasteMenuItem = g_menu_item_new("_Paste",NULL);
			g_menu_append_item(G_MENU(editMenu), pasteMenuItem);
			
			GMenuItem *selectAllMenuItem = g_menu_item_new("_Select All",NULL);
			g_menu_append_item(G_MENU(editMenu), selectAllMenuItem);
				
		g_menu_item_set_submenu(G_MENU_ITEM(editMenuItem), G_MENU_MODEL(editMenu));
		g_menu_append_item(G_MENU(main_menu_model), editMenuItem);
		
		GMenu *objectsMenu = g_menu_new();
		GMenuItem *objectsMenuItem = g_menu_item_new("Objects",NULL);
				
			GMenuItem *showObjectMenuItem = g_menu_item_new("Show objects",NULL);
			g_menu_append_item(G_MENU(objectsMenu), showObjectMenuItem);
				
		g_menu_item_set_submenu(G_MENU_ITEM(objectsMenuItem), G_MENU_MODEL(objectsMenu));
		g_menu_append_item(G_MENU(main_menu_model), objectsMenuItem);
		
		GMenu *windowMenu = g_menu_new();
		GMenuItem *windowMenuItem = g_menu_item_new("Window",NULL);
				
			GMenuItem *cascadeMenuItem = g_menu_item_new("Cascade",NULL);
			g_menu_append_item(G_MENU(windowMenu), cascadeMenuItem);
				
		g_menu_item_set_submenu(G_MENU_ITEM(windowMenuItem), G_MENU_MODEL(windowMenu));
		g_menu_append_item(G_MENU(main_menu_model), windowMenuItem);
		
		GMenu *runMenu = g_menu_new();
		GMenuItem *runMenuItem = g_menu_item_new("Run",NULL);
				
			GMenuItem *runGameMenuItem = g_menu_item_new("Run game",NULL);
			g_menu_append_item(G_MENU(runMenu), runGameMenuItem);
			
			GMenuItem *runLevelMenuItem = g_menu_item_new("Run level",NULL);
			g_menu_append_item(G_MENU(runMenu), runLevelMenuItem);
				
		g_menu_item_set_submenu(G_MENU_ITEM(runMenuItem), G_MENU_MODEL(runMenu));
		g_menu_append_item(G_MENU(main_menu_model), runMenuItem);
		
		GMenu *helpMenu = g_menu_new();
		GMenuItem *helpMenuItem = g_menu_item_new("Help",NULL);
				
			GMenuItem *aboutMenuItem = g_menu_item_new("_About",NULL);
			g_menu_append_item(G_MENU(helpMenu), aboutMenuItem);
				
		g_menu_item_set_submenu(G_MENU_ITEM(helpMenuItem), G_MENU_MODEL(helpMenu));
		g_menu_append_item(G_MENU(main_menu_model), helpMenuItem);
	
	GLOBAL_MAIN_MENU=gtk_popover_menu_bar_new_from_model(G_MENU_MODEL(main_menu_model));
	gtk_box_append(GTK_BOX(GLOBAL_MAIN_BOX),GLOBAL_MAIN_MENU);
}
