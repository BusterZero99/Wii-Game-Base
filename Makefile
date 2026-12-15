# Wii homebrew Makefile

.SUFFIXES:
.SECONDARY:

ifeq ($(strip $(DEVKITPPC)),)
$(error "Please set DEVKITPPC in your environment. export DEVKITPPC=<path to>devkitPPC")
endif

ROOT_DIR := $(abspath $(dir $(lastword $(MAKEFILE_LIST))))

include $(DEVKITPPC)/wii_rules

TARGET   := boot
BUILD    := build
SOURCES  := src
SOURCE_DIRS := $(shell find $(ROOT_DIR)/$(SOURCES) -type d)
INCLUDES := include
DATA     := data

CFLAGS   := -O2 -Wall $(MACHDEP) $(INCLUDE) -DHW_RVL

ifeq ($(DEBUG_BUILD),1)
CFLAGS += -DDEBUG_BUILD
endif

LDFLAGS  := -g $(MACHDEP) -Wl,-Map,$(notdir $@).map

LIBS     := -lgrrlib -lpngu `$(PREFIX)pkg-config freetype2 libpng libjpeg --libs` -lfat -lwiiuse -lbte -logc -lm
LIBDIRS  := $(PORTLIBS)

ifneq ($(BUILD),$(notdir $(CURDIR)))

export OUTPUT := $(ROOT_DIR)/$(TARGET)

export VPATH := $(SOURCE_DIRS) \
$(ROOT_DIR)/$(DATA)

export DEPSDIR := $(ROOT_DIR)/$(BUILD)

CFILES   := $(foreach dir,$(SOURCE_DIRS),$(notdir $(wildcard $(dir)/*.c)))
CPPFILES := $(foreach dir,$(SOURCE_DIRS),$(notdir $(wildcard $(dir)/*.cpp)))
SFILES   := $(foreach dir,$(SOURCE_DIRS),$(notdir $(wildcard $(dir)/*.S)))
sFILES   := $(foreach dir,$(SOURCE_DIRS),$(notdir $(wildcard $(dir)/*.s)))
BINFILES := WiiSans.ttf

ifeq ($(strip $(CPPFILES)),)
export LD := $(CC)
else
export LD := $(CXX)
endif

export OFILES := $(addsuffix .o,$(BINFILES)) $(CPPFILES:.cpp=.o) $(CFILES:.c=.o) $(sFILES:.s:.o) $(SFILES:.S:.o)

export INCLUDE := $(foreach dir,$(INCLUDES),-I$(ROOT_DIR)/$(dir)) \
$(foreach dir,$(LIBDIRS),-I$(dir)/include) \
-I$(ROOT_DIR)/$(BUILD) \
-I$(LIBOGC_INC)

export LIBPATHS := $(foreach dir,$(LIBDIRS),-L$(dir)/lib) -L$(LIBOGC_LIB)

export OUTPUT := $(ROOT_DIR)/$(TARGET)
.PHONY: $(BUILD) clean

$(BUILD):
	@[ -d $@ ] || mkdir -p $@
	@$(MAKE) --no-print-directory -C $(ROOT_DIR)/$(BUILD) -f $(ROOT_DIR)/Makefile

clean:
	@echo clean ...
	@rm -fr $(ROOT_DIR)/$(BUILD) $(OUTPUT).elf $(OUTPUT).dol

run:
	wiiload $(OUTPUT).dol

else

%.ttf.o: %.ttf
	@bin2s $< | $(AS) -o $@

$(OUTPUT).dol: $(OUTPUT).elf
$(OUTPUT).elf: $(OFILES)

-include $(DEPSDIR)/*.d

endif
