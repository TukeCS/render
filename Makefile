TARGET   := render
BUILD    := build
SRC_DIR  := src

CC       ?= gcc
CXX      ?= g++
PKG_CONFIG ?= pkg-config

CIMGUI   := third_party/cimgui
IMGUI    := $(CIMGUI)/imgui

GLFW_CFLAGS := $(shell $(PKG_CONFIG) --cflags glfw3)
GLFW_LIBS   := $(shell $(PKG_CONFIG) --libs glfw3)
LDLIBS      := $(GLFW_LIBS) -lGL -lm -ldl -lpthread

ifeq ($(DEBUG),1)
  OPT      := -O0 -g3 -fsanitize=address,undefined -fno-omit-frame-pointer
  LDFLAGS  += -fsanitize=address,undefined
else
  OPT      := -O2 -g
endif

IMGUI_DEFS := -DCIMGUI_USE_GLFW -DCIMGUI_USE_OPENGL3

CFLAGS   += -std=c99 -pedantic -Wall -Wextra -Wshadow -Wno-unused-parameter \
            $(OPT) -MMD -MP -DGL_GLEXT_PROTOTYPES \
            -isystem $(CIMGUI) $(GLFW_CFLAGS)

CXXFLAGS += -std=c++11 -O2 -g -MMD -MP -fno-exceptions -fno-rtti \
            -DIMGUI_IMPL_API='extern "C"' $(IMGUI_DEFS) \
            -I$(CIMGUI) -I$(IMGUI) -I$(IMGUI)/backends $(GLFW_CFLAGS)

SRCS      := $(wildcard $(SRC_DIR)/*.c)
OBJS      := $(SRCS:$(SRC_DIR)/%.c=$(BUILD)/%.o)

IMGUI_SRCS := $(CIMGUI)/cimgui.cpp \
              $(CIMGUI)/cimgui_impl.cpp \
              $(IMGUI)/imgui.cpp \
              $(IMGUI)/imgui_draw.cpp \
              $(IMGUI)/imgui_tables.cpp \
              $(IMGUI)/imgui_widgets.cpp \
              $(IMGUI)/imgui_demo.cpp \
              $(IMGUI)/backends/imgui_impl_glfw.cpp \
              $(IMGUI)/backends/imgui_impl_opengl3.cpp
IMGUI_OBJS := $(patsubst %.cpp,$(BUILD)/imgui/%.o,$(notdir $(IMGUI_SRCS)))
IMGUI_LIB  := $(BUILD)/libcimgui.a

vpath %.cpp $(CIMGUI) $(IMGUI) $(IMGUI)/backends

.PHONY: all run clean distclean deps check-glfw

all: check-glfw $(TARGET)

$(TARGET): $(OBJS) $(IMGUI_LIB)
	$(CXX) $(LDFLAGS) -o $@ $(OBJS) $(IMGUI_LIB) $(LDLIBS)

$(BUILD)/%.o: $(SRC_DIR)/%.c | $(BUILD) $(CIMGUI)/cimgui.h
	$(CC) $(CFLAGS) -c $< -o $@

$(IMGUI_LIB): $(IMGUI_OBJS)
	$(AR) rcs $@ $^

$(BUILD)/imgui/%.o: %.cpp | $(BUILD)/imgui
	$(CXX) $(CXXFLAGS) -c $< -o $@

$(BUILD) $(BUILD)/imgui:
	mkdir -p $@

$(CIMGUI)/cimgui.h:
	$(MAKE) deps

deps:
	git submodule update --init --recursive

check-glfw:
	@$(PKG_CONFIG) --exists glfw3 || { \
	  echo "error: GLFW not found. Install it with: sudo pacman -S glfw"; exit 1; }

run: all
	./$(TARGET)

clean:
	rm -f $(OBJS) $(OBJS:.o=.d) $(TARGET)

distclean:
	rm -rf $(BUILD) $(TARGET)

-include $(OBJS:.o=.d) $(IMGUI_OBJS:.o=.d)
