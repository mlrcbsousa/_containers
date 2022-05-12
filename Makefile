#~#~#~#~#~#~#~#~#~#~#~#~#~#~#~#~#~#~#~#~#~#~#~#~#~#~#~#~#~#~#~#~#~#~#~#~#~#~#
#                                                                           #
#   Makefile                                                                #
#    by ejuliao- (Brhaka)                                                   #
#                                                                           #
#    Options: (make OPTION)                                                 #
#     debug -> Compiles with "-g" flag                                      #
#     debugger -> Compiles with "-g" flag and opens LLDB / GDB              #
#     sanitizer -> Compiles with "-g" and "-fsanitize=address" flags        #
#     noflags -> Compiles without "-Wall", "-Wextra" and "-Werror" flags    #
#                                                                           #
#~#~#~#~#~#~#~#~#~#~#~#~#~#~#~#~#~#~#~#~#~#~#~#~#~#~#~#~#~#~#~#~#~#~#~#~#~#~#


#######  ~~~   Initial variable setup   ~~~  #######

NAME := ft_containers
INTRANAME := intra_containers
SRCS_DIR := ./srcs
T_SRCS_DIR := ./srcs/tests
OBJS_DIR := ./objs
T_OBJS_DIR := ./objs/tests
RAW_SRCS := main.cpp
RAW_T_SRCS := my_tests.cpp vector_tests.cpp stack_tests.cpp map_tests.cpp set_tests.cpp
SRCS := $(addprefix $(SRCS_DIR)/, $(RAW_SRCS))
T_SRCS := $(addprefix $(T_SRCS_DIR)/, $(RAW_T_SRCS))
OBJS := $(patsubst $(SRCS_DIR)/%.cpp, $(OBJS_DIR)/%.o, $(SRCS))
T_OBJS := $(patsubst $(T_SRCS_DIR)/%.cpp, $(T_OBJS_DIR)/%.o, $(T_SRCS))
DPND := $(OBJS:.o=.d)
INCLUDES := -I./includes
COMPILER := clang++
WWW_FLAGS := -Wall -Wextra -Werror -Wshadow -pedantic-errors -std=c++98
OPT_FLAGS := -O3
INC_FLAGS := -MD
TMP_FILE := Makefile.tmp
FT := 1 # Default

####################################################


#######  ~~~   Compilation setup   ~~~  #######

# Ensures that TMP_FILE exists before calling awk
$(shell touch $(TMP_FILE))

# Reads DEBUG option from TMP_FILE if user hasn't provided it
ifndef DEBUG
	ifeq ($(shell awk 'NR==1 {print $$3}' $(TMP_FILE)),1)
		DEBUG = 1
	else
		DEBUG = 0
	endif
else
	PRE_EXECUTE = clean
endif

# Reads SANITIZER option from TMP_FILE if user hasn't provided it
ifndef SANITIZER
	ifeq ($(shell awk 'NR==2 {print $$3}' $(TMP_FILE)),1)
		SANITIZER = 1
	else
		SANITIZER = 0
	endif
else
	PRE_EXECUTE = clean
endif

# Reads NO_FLAGS option from TMP_FILE if user hasn't provided it
ifndef NO_FLAGS
	ifeq ($(shell awk 'NR==3 {print $$3}' $(TMP_FILE)),1)
		NO_FLAGS = 1
	else
		NO_FLAGS = 0
	endif
else
	PRE_EXECUTE = clean
endif

# Configure DEBUG
ifeq ($(DEBUG),1)
	DEBUG_FLAGS = -g
	OPT_FLAGS =
endif

# Configure SANITIZER
ifeq ($(SANITIZER),1)
	DEBUG_FLAGS = -g -fsanitize=address
	OPT_FLAGS =
endif

# Configure NO_FLAGS
ifeq ($(NO_FLAGS),1)
	WWW_FLAGS =
endif

$(shell echo "DEBUG = $(DEBUG)\nSANITIZER = $(SANITIZER)\nNO_FLAGS = $(NO_FLAGS)" > $(TMP_FILE))

ifeq ($(shell uname -s),Linux)
	DEBUGGER = gdb
endif

ifeq ($(shell uname -s),Darwin)
	DEBUGGER = lldb
endif

###############################################


#######  ~~~   Rules and commands setup   ~~~  #######

.PHONY: all
all: $(PRE_EXECUTE)
	@printf "[\e[1;34mPreparing objects\e[0m]\n\n"
	@$(MAKE) $(NAME) --no-print-directory

$(OBJS_DIR)/%.o: $(SRCS_DIR)/%.cpp
	$(shell [ ! -d $(@D) ] && mkdir -p $(@D))
	$(COMPILER) $(WWW_FLAGS) $(OPT_FLAGS) $(INC_FLAGS) $(DEBUG_FLAGS) $(INCLUDES) -c -o $@ $<

$(T_OBJS_DIR)/%.o: $(T_SRCS_DIR)/%.cpp
	$(shell [ ! -d $(@D) ] && mkdir -p $(@D))
	$(COMPILER) $(WWW_FLAGS) $(OPT_FLAGS) $(INC_FLAGS) $(DEBUG_FLAGS) $(INCLUDES) -c -o $@ $<

$(NAME): $(OBJS)
	@printf "\n[\e[1;34mCompiling $(NAME)\e[0m]\n\n"
	$(COMPILER) $(WWW_FLAGS) $(OPT_FLAGS) $(INC_FLAGS) $(DEBUG_FLAGS) $(INCLUDES) $(OBJS) -o $(NAME)

	@printf "\n[\e[0;32mCompilation done. $(NAME) ready.\e[0m]\n"

.PHONY: tests
tests: $(T_OBJS) $(T_OBJS_DIR)/intra_main.o
	@printf "\n[\e[1;34mCompiling tests\e[0m]\n\n"
	$(COMPILER) $(WWW_FLAGS) $(OPT_FLAGS) $(INC_FLAGS) $(DEBUG_FLAGS) $(INCLUDES) $(T_OBJS) -o tests
	$(COMPILER) $(WWW_FLAGS) $(OPT_FLAGS) $(INC_FLAGS) $(DEBUG_FLAGS) $(INCLUDES) $(T_OBJS_DIR)/intra_main.o -o $(INTRANAME)

	@printf "\n[\e[0;32mCompilation done. tests ready.\e[0m]\n"

.PHONY: clean
clean:
	@printf "[\e[1;33mCleaning\e[0m]\n\n"
	rm -f $(OBJS)
	rm -f $(T_OBJS)
	rm -f $(DPND)
	rm -f $(T_OBJS_DIR)/intra_main.o
	@$(shell if [[ "$(shell test -d $(OBJS_DIR) && find $(OBJS_DIR) -type f | wc -l)" -eq 0 ]]; then rm -rf $(OBJS_DIR); fi;)

.PHONY: fclean
fclean: clean
	rm -f $(NAME)
	rm -f intra_containers
	rm -f stl_containers
	rm -f tests
	rm -f $(TMP_FILE)

.PHONY: re
re:
	@$(MAKE) fclean --no-print-directory
	@printf "\n"
	@$(MAKE) all --no-print-directory

.PHONY: debugger
debugger: debug
	@printf "\n[\e[1;34mStarting $(DEBUGGER)\e[0m]\n\n"
	$(DEBUGGER) ./$(NAME)

.PHONY: sanitizer
sanitizer:
	@$(MAKE) all SANITIZER=1 --no-print-directory

.PHONY: debug
debug:
	@$(MAKE) all DEBUG=1 --no-print-directory

.PHONY: noflags
noflags:
	@$(MAKE) all NO_FLAGS=1 --no-print-directory

-include $(DPND)

######################################################
