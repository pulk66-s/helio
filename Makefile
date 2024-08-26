CXX 		= g++

EXE 			= helio
IMGUI_DIR 		= lib/imgui
RPC_DIR			= lib/rpc
NLOHMANN_DIR	= lib/nlohmann

SOURCES 	= src/main.cpp								\
			src/Api/BackendApi.cpp						\
			src/Api/RabbitMQ.cpp						\
			src/Api/Routes/User.cpp						\
			src/Api/Data/Request.cpp					\
			src/Game/launch.cpp							\
			src/SDL2/init.cpp							\
			src/Game/Player.cpp							\
			src/Game/Session.cpp						\
			src/Graphic/launch.cpp						\
			src/Graphic/Window/HelloWindow.cpp			\
			src/Graphic/Window/SDLWindow.cpp			\
			src/Graphic/Window/GameWindow.cpp			\
			src/Graphic/Window/SessionWindow.cpp		\
			src/Graphic/Frame/HelloFrame.cpp			\
			src/Graphic/Frame/LoginFrame.cpp			\
			src/Graphic/Frame/AFrame.cpp				\
			src/Graphic/Frame/PlayerFrame.cpp			\
			src/Graphic/Frame/PlayerInventoryFrame.cpp	\
			src/Graphic/Input/Text.cpp					\
			src/Graphic/Text.cpp						\
			src/Graphic/Table.cpp						\
			src/Graphic/Button.cpp						\

SOURCES 	+= $(IMGUI_DIR)/imgui.cpp $(IMGUI_DIR)/imgui_demo.cpp $(IMGUI_DIR)/imgui_draw.cpp $(IMGUI_DIR)/imgui_tables.cpp $(IMGUI_DIR)/imgui_widgets.cpp
SOURCES 	+= $(IMGUI_DIR)/backends/imgui_impl_sdl2.cpp $(IMGUI_DIR)/backends/imgui_impl_sdlrenderer2.cpp
OBJS		:= $(SOURCES:.cpp=.o)
UNAME_S 	:= $(shell uname -s)

CXXFLAGS	:= -I./src -L./lib -L/usr/bin
CXXFLAGS 	+= -I$(IMGUI_DIR) -I$(IMGUI_DIR)/backends
CXXFLAGS	+= -I$(RPC_DIR)
CXXFLAGS	+= -I$(NLOHMANN_DIR)
CXXFLAGS 	+= -g -W -Wall -Wextra -Wformat -Wdelete-incomplete
CXXFLAGS	+= -lamqpcpp -lpthread -ldl
LIBS =

##---------------------------------------------------------------------
## BUILD FLAGS PER PLATFORM
##---------------------------------------------------------------------

ifeq ($(UNAME_S), Linux) #LINUX
	ECHO_MESSAGE = "Linux"
	LIBS += -lGL -ldl `sdl2-config --libs`

	CXXFLAGS += `sdl2-config --cflags`
	CFLAGS = $(CXXFLAGS)
endif

ifeq ($(UNAME_S), Darwin) #APPLE
	ECHO_MESSAGE = "Mac OS X"
	LIBS += -framework OpenGL -framework Cocoa -framework IOKit -framework CoreVideo `sdl2-config --libs`
	LIBS += -L/usr/local/lib -L/opt/local/lib

	CXXFLAGS += `sdl2-config --cflags`
	CXXFLAGS += -I/usr/local/include -I/opt/local/include
	CFLAGS = $(CXXFLAGS)
endif

ifeq ($(OS), Windows_NT)
	ECHO_MESSAGE = "MinGW"
	LIBS += -lgdi32 -lopengl32 -limm32 `pkg-config --static --libs sdl2`

	CXXFLAGS += `pkg-config --cflags sdl2`
	CFLAGS = $(CXXFLAGS)
endif

##---------------------------------------------------------------------
## BUILD RULES
##---------------------------------------------------------------------

%.o:%.cpp
	$(CXX) $(CXXFLAGS) -c -o $@ $<

%.o:$(IMGUI_DIR)/%.cpp
	$(CXX) $(CXXFLAGS) -c -o $@ $<

%.o:$(IMGUI_DIR)/backends/%.cpp
	$(CXX) $(CXXFLAGS) -c -o $@ $<

all: $(EXE)
	@echo Build complete for $(ECHO_MESSAGE)

objs: $(OBJS)

$(EXE): $(OBJS)
	$(CXX) -o $@ $^ $(CXXFLAGS) $(LIBS)

clean:
	$(RM) $(OBJS)

fclean: clean
	$(RM) $(EXE)

re: fclean all
