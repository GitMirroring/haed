
CC = gcc

NAME = main

SRCS = $(wildcard *.c)

OBJS = $(SRCS:.c=.o) $(filter-out ../../.build/src/main.o,$(shell find ../../.build -regex '.*\.o'))

PKG_CONF = gtk+-3.0

CFLAGS = $(if $(PKG_CONF),$(shell pkg-config --cflags $(PKG_CONF))) -g
CFLAGS += -MMD -MP
CFLAGS += $(addprefix -I,$(shell find ../../inc/ -type d)) -I../../../include/blibc/src -I../../../include/gtk_menu_list -I../../../include/lexca/src 

LDFLAGS = $(if $(PKG_CONF),$(shell pkg-config --libs $(PKG_CONF))) -lrt -lm -leksparent -lzip
LDFLAGS += -Wl,-Bstatic -L../../../include/lexca/src -L../../../include/gtk_menu_list -L../../../include/blibc/src -lblibc -lGtkMenuList -llexca -Wl,-Bdynamic

CFLAGS += $(if $(NO_ASAN),,-fsanitize=address)
LDFLAGS += $(if $(NO_ASAN),,-fsanitize=address)

IS_TARGET_DONE = $(if $(shell $(MAKE) -n -q -C $1 $2 &>/dev/null && echo ok),,$1/_$2)

CHECK_ROOT = $(call IS_TARGET_DONE,../..,all)

all: $(NAME)

$(NAME): $(OBJS) $(CHECK_ROOT)
	$(CC) $(OBJS) -o $@ $(LDFLAGS)

%.o: %.c 
	$(CC) $< -c -o $@ $(CFLAGS)

.PHONY: $(CHECK_ROOT)
$(CHECK_ROOT):
	$(MAKE) -C ../.. all

run: all
	./$(NAME)
	
gdb: all
	gdb --args ./$(NAME)
	
valgrind: all
	valgrind --leak-check=yes --leak-check=full --show-leak-kinds=all -v ./$(NAME)
	
-include $(OBJS:.o=.d)
