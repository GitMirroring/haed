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

typedef struct Haed_dialog_get_object_from_selection_data_data
{
	pthread_mutex_t *mut;
	pthread_cond_t *cond;
	
	GtkWidget *parent;
	
	//implementation dependent
	EksParent *ret;
}Haed_dialog_get_object_from_selection_data_data;

//==========================GET OBJECT FROM SELECTION WINDOW=======================
static EksParent *haed_dialog_get_object_from_selection_Object;
static GtkWidget *haed_dialog_get_object_from_selection_Window;

//when clicked on an object
void haed_get_object_from_selection_object_select(GtkWidget *widget,gpointer data)
{
	if(((EksParent*)data)->name!=NULL)
	{
		b_tm("set data %p",data);
		haed_dialog_get_object_from_selection_Object=data;
		
		gtk_dialog_response(GTK_DIALOG(haed_dialog_get_object_from_selection_Window),1);
	}
	else
	{
		printf("ERROR (haed_get_object_from_selection_object_select)! Could not retrieve object!\n");
	}
}

static void _haed_dialog_get_object_from_selection_responce(GtkDialog *dialog,int response_id, gpointer user_data)
{
	int (*user_function)(EksParent *,void*)=user_data;
	void *user_function_user_data=g_object_get_data(G_OBJECT(dialog),"_dialog_user_data");

	if(response_id==1)
	{
		user_function(haed_dialog_get_object_from_selection_Object,user_function_user_data);
	}
	else
	{
		printf("ERROR (haed_dialog_get_object_from_selection): Could not get object!\n");
		user_function(NULL,user_function_user_data);
		return;
	}
	
	gtk_window_destroy(GTK_WINDOW(dialog));
}

//the window
void haed_dialog_get_object_from_selection_dialog(int (*user_function)(EksParent *, void *user_data), void *user_data)
{
	//reset haed_dialog_get_object_from_selection_Object
	haed_dialog_get_object_from_selection_Object=NULL;
	
	//define the window
	haed_dialog_get_object_from_selection_Window=gtk_dialog_new();
	g_object_set_data(G_OBJECT(haed_dialog_get_object_from_selection_Window),"_dialog_user_data",user_data);
	g_signal_connect(haed_dialog_get_object_from_selection_Window, "response",G_CALLBACK (_haed_dialog_get_object_from_selection_responce), user_function);
	g_signal_connect (GTK_WIDGET (gtk_dialog_get_content_area(GTK_DIALOG(haed_dialog_get_object_from_selection_Window))), "destroy",G_CALLBACK (haed_destroy_window_only), GLOBAL_MAIN_GET_OBJECT_BOX); //will destroy when its box is destroyed
	gtk_dialog_add_button(GTK_DIALOG(haed_dialog_get_object_from_selection_Window),_("Cancel"),GTK_RESPONSE_NO);
	
	gtk_box_append(GTK_BOX(gtk_dialog_get_content_area(GTK_DIALOG(haed_dialog_get_object_from_selection_Window))),GLOBAL_MAIN_GET_OBJECT_BOX);
	
	//show the dialog
	gtk_widget_show(haed_dialog_get_object_from_selection_Window);
}

int _haed_dialog_get_object_from_selection(EksParent *result, void *user_data)
{
	Haed_dialog_get_object_from_selection_data_data *conv=user_data;
	
	pthread_mutex_t *mut=conv->mut;
	pthread_cond_t *cond=conv->cond;
	
	pthread_mutex_lock(mut);
	
	b_tm("RESULT %p",result);
	conv->ret=result;
	
	pthread_cond_signal(cond);
	
	pthread_mutex_unlock(mut);
	
	return 0;
}

static gboolean _haed_dialog_get_object_from_selection_funct(gpointer user_data)
{
	Haed_dialog_get_object_from_selection_data_data *conv=user_data;

/*	fprintf(stdout,"%s:%d trigg [%d] %d\n",__FILE__,__LINE__,pthread_self(),*data);*/
	haed_dialog_get_object_from_selection_dialog(_haed_dialog_get_object_from_selection,conv);
	
	return FALSE;
}

/**
	For use in thread
*/
EksParent *haed_dialog_get_object_from_selection(GtkWidget *parent)
{
	pthread_mutex_t mut;
	pthread_cond_t cond;
	
	pthread_mutex_init(&mut, NULL);
	pthread_cond_init(&cond,NULL);
	
/*	void *sendarr[]={parent,&mut,&cond,&ret};*/
	Haed_dialog_get_object_from_selection_data_data sendarr={.mut=&mut,.cond=&cond,.parent=parent,.ret=NULL};
	g_idle_add(_haed_dialog_get_object_from_selection_funct,&sendarr);
	
	pthread_mutex_lock(&mut);
	pthread_cond_wait(&cond, &mut);
	pthread_mutex_unlock(&mut);
	
	b_tm("RETVAL %p",sendarr.ret);
	return sendarr.ret;
}
