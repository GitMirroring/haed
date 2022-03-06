###################################
#	The MIT License (MIT)
#
#	Copyright (c) 2019 Florian Evaldsson <florian.evaldsson@telia.com>
#
#	Permission is hereby granted, free of charge, to any person obtaining a copy
#	of this software and associated documentation files (the "Software"), to deal
#	in the Software without restriction, including without limitation the rights
#	to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
#	copies of the Software, and to permit persons to whom the Software is
#	furnished to do so, subject to the following conditions:
#
#	The above copyright notice and this permission notice shall be included in
#	all copies or substantial portions of the Software.
#
#	THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
#	IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
#	FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
#	AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
#	LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
#	OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN
#	THE SOFTWARE. 
###################################

NAME = GtkMenuList
VERSION = 0.1

###################################
#	GENERAL STUFF
###################################

CC = gcc
PKG_CONF = $(shell pkg-config --cflags --libs gtk+-3.0)

CFLAGS = $(PKG_CONF) -std=c99 -D_GNU_SOURCE

###################################
#	DECLARING OBJECTS AND SUCH
###################################

SRCS=$(wildcard *.c)

OBJS=$(SRCS:.c=.o)

SHARED_LIBNAME=lib$(NAME).so.$(VERSION)
STATIC_LIBNAME=lib$(NAME).a

SONAME = lib$(NAME).so.$(word 1,$(subst ., ,$(VERSION)))

###################################
#	ALL BUILD OPTIONS
###################################

all: $(SHARED_LIBNAME) $(STATIC_LIBNAME)

$(SHARED_LIBNAME): $(OBJS) 
	$(CC) -shared -Wl,-soname,$(SONAME) -o $@ $^

$(STATIC_LIBNAME): $(OBJS) 
	ar rcs $@ $^
	
.c.o:
	$(CC) -c -fPIC $(CFLAGS) $< -o $@
	
clean:
	rm -f ./*.o
	rm -f ./*.so
	rm -f ./*.so.$(VERSION)
	rm -f ./*.a

install: all
	cp $(NAME).h /usr/include/$(NAME).h
	cp $(SHARED_LIBNAME) /usr/lib/$(SHARED_LIBNAME)
	ln -s /usr/lib/$(SHARED_LIBNAME) /usr/lib/$(SHARED_LIBNAME:.so.$(VERSION)=.so)
	
uninstall: clean
	rm /usr/include/$(NAME).h
	rm /usr/lib/$(SHARED_LIBNAME)
	rm /usr/lib/$(SHARED_LIBNAME:.so.$(VERSION)=.so)
	
doc:
	doxygen ./../doc/doxygen_conf
