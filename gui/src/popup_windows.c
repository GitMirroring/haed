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

//NEW CONDITION WINDOW
void NewCondition(GtkWidget *widget,gpointer data)
{
	ConWindow = gtk_window_new (GTK_WINDOW_TOPLEVEL);
	gtk_window_set_title(GTK_WINDOW(ConWindow), "New Condition");
	gtk_window_set_default_size(GTK_WINDOW(ConWindow), 300, 200);
	g_signal_connect (GTK_WIDGET (ConWindow), "destroy",G_CALLBACK (DestroyWindowOnly), MAIN_ConditionsBox);

	gtk_container_add(GTK_CONTAINER(ConWindow),MAIN_ConditionsBox);
	
	gtk_widget_show_all(ConWindow);
}
