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

NAME ?= Program

#######################################################
#STD OPTIONS
#######################################################

CC := gcc
DEBUG_TOOL := ddd #nemiver

#######################################################
#COMPILER DIRS
#######################################################

OUTDIR := .build

SRC_DIR := src
INC_DIR := inc
INCGEN_DIR := incgen
INCGEN_DEST_DIR := $(INC_DIR)/gen


#### SRC ####

PROGRAM_LOCATION ?= ./program.c

SRCS := $(wildcard ./src/*.c)
SRCS += $(PROGRAM_LOCATION)

INCLUDES := $(INC_DIR)
INCLUDES += $(INCGEN_DEST_DIR)

#######################################################
#COMPILER OPTIONS
#######################################################

RUN_LEVEL?=

CFLAGS=-std=c99 -g -Wall
CFLAGS += $(shell pkg-config --cflags glib-2.0)
CFLAGS += $(addprefix -I,$(INCLUDES)/)
CFLAGS += $(RUN_LEVEL) 

LDFLAGS=-lm -lSDL2 -lSDL2_image -lSDL2_ttf -lSDL2_mixer
LDFLAGS += $(shell pkg-config --libs glib-2.0)

#######################################################
#OUT GLOBALS
#######################################################

OBJS := $(addprefix $(OUTDIR)/,$(patsubst %.s,%.o,$(patsubst %.c,%.o,$(SRCS))))
#HEADERS := $(addprefix $(INCGEN_DEST_DIR)/,$(notdir $(SRCS:.c=.h)))

#######################################################
#USER FUNCTIONS
#######################################################

#GENERATE_HEADER = echo -e "//This file was generated! Dont touch!\n\#pragma once\n\n"> $1; $(if $3,echo "$$(cat $3)">>$1;,) echo -e "\n\n$$(makeheaders -h $2)" | sed -n '/\#define INTERFACE 0/q;p' >> $1; echo "generating $1 ..."

#######################################################
#COMPILING SELECTIONS
#######################################################

all: $(NAME)

$(NAME): $(OBJS) 
	$(CC) $(LDFLAGS) -o $(NAME) $^
	
$(OUTDIR)/%.o: %.c
	mkdir -p $(@D)
	$(CC) $(CFLAGS) -c -o $@ $< $(EXTRAS)

#$(INCGEN_DEST_DIR):
#	mkdir -p $@

#$(INCGEN_DEST_DIR)/%.h: $(SRC_DIR)/%.c $(INCGEN_DIR)/%.gen.h | $(INCGEN_DEST_DIR)
#	@$(call GENERATE_HEADER,$@,$(word 1,$^),$(word 2,$^))
#	
#$(INCGEN_DEST_DIR)/%.h: $(SRC_DIR)/%.c | $(INCGEN_DEST_DIR)
#	@$(call GENERATE_HEADER,$@,$(word 1,$^),)

##program.c
#$(INCGEN_DEST_DIR)/%.h: %.c | $(INCGEN_DEST_DIR)
#	@$(call GENERATE_HEADER,$@,$(word 1,$^),)

test:
	$(MAKE) -C . run PROGRAM_LOCATION=./ttftest/program.c
	
run: all
	./$(NAME)
	
clean:
	rm -f $(OBJS)
	
debug:
	$(DEBUG_TOOL) ./$(NAME)
	
valgrind: all
	$(CC) main.c $(CFLAGS) $(LDFLAGS) -o $(NAME) -g -Wall
	valgrind  --track-origins=yes --tool=memcheck ./$(NAME)
