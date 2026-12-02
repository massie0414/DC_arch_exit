.DEFAULT_GOAL := all
SHELL := /bin/bash
.SHELLFLAGS := -e -o pipefail -c
.DELETE_ON_ERROR:

ifeq ($(strip $(KOS_BASE)),)
$(error KOS_BASE is not set. Use build.ps1 or a DreamSDK Shell)
endif

NAME := arch_exit_sample
TARGET := build/$(NAME).elf
SRCS := src/main.c
OBJS := $(patsubst src/%.c,build/%.o,$(SRCS))
DEPS := $(OBJS:.o=.d)
CFLAGS := -std=gnu17 -O2 -Wall -Wextra -Werror -MMD -MP

include $(KOS_BASE)/Makefile.rules

.PHONY: all clean
all: $(TARGET)

build:
	mkdir -p $@

build/%.o: src/%.c Makefile | build
	kos-cc $(CFLAGS) -c $< -o $@

$(TARGET): $(OBJS)
	kos-cc -o $@ $(OBJS)

clean:
	$(RM) $(OBJS) $(DEPS) $(TARGET)

-include $(DEPS)
