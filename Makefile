CC      := clang
CFLAGS  := -std=c99 -Wall -Wextra -g -fsanitize=address,undefined -I.

DAYS    := $(patsubst %/,%,$(wildcard day*/))
TARGETS := $(foreach d,$(DAYS),$(d)/$(d))

.PHONY: all clean $(DAYS) $(addprefix run-,$(DAYS))

all: $(TARGETS)

define DAY_RULES
$(1)/$(1): $(1)/$(1).c base.h
	$$(CC) $$(CFLAGS) $$< -o $$@

$(1): $(1)/$(1)

run-$(1): $(1)/$(1)
	cd $(1) && ./$(1)
endef

$(foreach d,$(DAYS),$(eval $(call DAY_RULES,$(d))))

clean:
	rm -f $(TARGETS)
