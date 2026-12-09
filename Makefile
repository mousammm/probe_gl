CFLAGS += -ggdb
CFLAGS += -I./libs/

LDFLAGS += -L./libs/
LDLIBS  += -l:libglfw3.a
LDLIBS  += -lm

SRCS += ./src/main.c
SRCS += ./libs/_glad/glad.c

OBJDIR = build
OBJS = $(patsubst %.c, $(OBJDIR)/%.o, $(SRCS))

def: main run

main: $(OBJS)
	gcc $(LDFLAGS) -o main $(OBJS) $(LDLIBS)

$(OBJDIR)/%.o: %.c
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -c $< -o $@

run:
	./main

clean:
	rm -rf $(OBJDIR) main

.PHONY: run clean
