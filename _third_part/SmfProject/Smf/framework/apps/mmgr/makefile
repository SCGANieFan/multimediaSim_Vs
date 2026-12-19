CUR_DIR := $(dir $(lastword $(MAKEFILE_LIST)))
OBJ_CPP := $(patsubst $(CUR_DIR)%,%,$(wildcard $(CUR_DIR)*.cpp))
OBJ_C := $(patsubst $(CUR_DIR)%,%,$(wildcard $(CUR_DIR)*.c))
OBJ_S := $(patsubst $(CUR_DIR)%,%,$(wildcard $(CUR_DIR)*.s))

COMPILE_SRCS := $(OBJ_C:.c=.o) $(OBJ_S:.S=.o) $(OBJ_CPP:.cpp=.o)

COMPILE_SRCS += \
    api/ \
    apps/ 

COMPILE_FLAGS += \
    -I$(CUR_DIR) \
    -I$(CUR_DIR)/apps 
#     -I$(CUR_DIR)../core/base \
#     -I$(CUR_DIR)../core/container \
#     -I$(CUR_DIR)../core/dbg \
#     -I$(CUR_DIR)../core/misc \
#     -I$(CUR_DIR)../core/msg \
#     -I$(CUR_DIR)../core/plugin \
#     -I$(CUR_DIR)../core/script \
#     -I$(CUR_DIR)../core/shm \
#     -I$(CUR_DIR)../core/std
#     -I$(CUR_DIR)media \
#     -I$(CUR_DIR)priv
