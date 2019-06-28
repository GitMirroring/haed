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

NAME = lexca

VERSION = 0.1

#######################################################
#STD OPTIONS
#######################################################

CC	= gcc

#######################################################
#LEXER AND PARSER
#######################################################

DEFS_DIR = defs

LEXER_SRC = lexer.l
PARSER_SRC = parser.y

LEXER = $(DEFS_DIR)/$(LEXER_SRC:.l=.c)
PARSER = $(DEFS_DIR)/$(PARSER_SRC:.y=.c)

LEXER_H = $(LEXER:.c=.h)
PARSER_H = $(PARSER:.c=.h)

#######################################################
#COMPILER DIRS
#######################################################

FILES	= $(wildcard ./*c)
FILES += $(LEXER)
FILES += $(PARSER)

#######################################################
#COMPILER OPTIONS
#######################################################

CFLAGS = -g -Wall -std=c99 
CFLAGS += -D_POSIX_C_SOURCE=1
CFLAGS += -fPIC
CFLAGS += -I.

LDFLAGS = 

OBJS = $(FILES:.c=.o)

SHARED_LIBNAME=lib$(NAME).so.$(VERSION)
STATIC_LIBNAME=lib$(NAME).a

SONAME = lib$(NAME).so.$(word 1,$(subst ., ,$(VERSION)))

#######################################################
#COMPILING SELECTIONS
#######################################################

all: $(LEXER) $(PARSER) $(SHARED_LIBNAME) $(STATIC_LIBNAME)

$(SHARED_LIBNAME): $(OBJS)
	$(CC) -shared -Wl,-soname,$(SONAME) $(LDFLAGS) -o $@ $^

$(STATIC_LIBNAME): $(OBJS) 
	ar rcs $@ $^

.c.o:
	$(CC) $(CFLAGS) $^ -c -o $@

lib: lexer parser

defs:
	mkdir -p $@

$(LEXER): | defs
	flex --outfile="$(LEXER)" --header-file="$(LEXER_H)" $(LEXER_SRC)
 
$(PARSER): $(LEXER) | defs
	bison -o "$(PARSER)" --defines="$(PARSER_H)" $(PARSER_SRC) -d

clean:
	rm -f *.o
	rm -f $(LIBNAME)
	rm -f lexer.c lexer.h parser.c parser.h
	rm -f ./*.a
	
install: all
	cp $(NAME).h /usr/include/$(NAME).h
	cp $(SHARED_LIBNAME) /usr/lib/$(SHARED_LIBNAME)
	ln -s /usr/lib/$(SHARED_LIBNAME) /usr/lib/$(SHARED_LIBNAME:.so.$(VERSION)=.so)
	
uninstall: clean
	rm /usr/include/$(NAME).h
	rm /usr/lib/$(SHARED_LIBNAME)
	rm /usr/lib/$(SHARED_LIBNAME:.so.$(VERSION)=.so)
