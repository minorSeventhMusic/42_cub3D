# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: cbotel <cbotel@student.42berlin.de>        +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2025/09/03 11:02:24 by cbotel            #+#    #+#              #
#    Updated: 2025/10/30 12:57:32 by cbotel           ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

# Source and object dirs
SRCD = src
OBJD = obj
INCL = includes

# Source files (organized by feature)
SRC = \
		$(SRCD)/core/main.c \
		$(SRCD)/core/image.c \
		$(SRCD)/core/loop.c \
		$(SRCD)/core/vec_helpers.c \
		$(SRCD)/engine/raycast/dda.c \
		$(SRCD)/engine/raycast/init_dda.c \
		$(SRCD)/engine/entities/door.c \
		$(SRCD)/engine/entities/door_update.c \
		$(SRCD)/engine/entities/door_interaction.c \
		$(SRCD)/engine/resources/exit_free.c \
		$(SRCD)/engine/resources/free_map.c \
		$(SRCD)/engine/render/column.c \
		$(SRCD)/engine/render/slice.c \
		$(SRCD)/engine/render/textures.c \
		$(SRCD)/engine/player/player_init.c \
		$(SRCD)/engine/player/player_movement.c \
		$(SRCD)/engine/player/player_movement_utils.c \
		$(SRCD)/engine/player/player_rotation.c \
		$(SRCD)/engine/player/player_utils.c \
		$(SRCD)/engine/player/player_mouse.c \
		$(SRCD)/engine/minimap/minimap.c \
		$(SRCD)/engine/minimap/minimap_init.c \
		$(SRCD)/engine/minimap/minimap_utils.c \
		$(SRCD)/engine/minimap/minimap_rays.c \
		$(SRCD)/engine/minimap/minimap_canvas.c \
		$(SRCD)/engine/minimap/minimap_color.c \
		$(SRCD)/engine/minimap/minimap_helpers.c \
		$(SRCD)/engine/minimap/minimap_prepare.c \
		$(SRCD)/parsing/core/file_parser.c \
		$(SRCD)/parsing/core/parser_utils.c \
		$(SRCD)/parsing/map/map_loader.c \
		$(SRCD)/parsing/map/map_loader_utils.c \
		$(SRCD)/parsing/map/map_validation.c \
		$(SRCD)/parsing/map/map_validation_utils.c \
		$(SRCD)/parsing/map/player_setup.c \
		$(SRCD)/parsing/map/doors_init.c \
		$(SRCD)/parsing/colors/color_parser.c \
		$(SRCD)/parsing/textures/texture_parser.c \
		$(SRCD)/parsing/utils/string_utils.c \
		$(SRCD)/parsing/utils/general_utils.c \
		$(SRCD)/parsing/utils/get_next_line.c \
		$(SRCD)/parsing/utils/get_next_line_utils.c\
		$(SRCD)/engine/render/render.c


# Headers
HEAD = $(INCL)/cub3d.h

# External Libs
LFLAGS = -lmlx -lXext -lX11 -lm -lz

# Object files
OBJ = $(patsubst $(SRCD)/%.c, $(OBJD)/%.o, $(SRC))

# Compiler settings
CC = cc
CFLAGS = -Wall -Wextra -Werror -g -I$(SRCD)/parsing/utils
RM = rm -rf

# Output binary
NAME = cub3D

# Colors
RED		:= \033[31m
GREEN	:= \033[32m
YELLOW	:= \033[33m
RESET	:= \033[0m

# Build all
all: check_norm build

# Build step
build: $(NAME)
	@echo "$(GREEN)Build successful: All targets are up-to-date!$(RESET)"

# Linking step
$(NAME): $(OBJ)
	@echo "$(YELLOW)Linking $(NAME)...$(RESET)"
	@$(CC) $(CFLAGS) $(OBJ) -o $(NAME) $(MLX) $(LFLAGS)

# Object file compilation
$(OBJD)/%.o: $(SRCD)/%.c $(HEAD)
	@echo "$(YELLOW)Compiling $<...$(RESET)"
	@mkdir -p $(dir $@)
	@$(CC) $(CFLAGS) -I$(INCL) -c $< -o $@

# Cleaning object files
clean:
	@echo "$(YELLOW)Cleaning up objects...$(RESET)"
	@$(RM) $(OBJD)

# Full clean (also removes binary)
fclean: clean
	@echo "$(YELLOW)Removing executable $(NAME)...$(RESET)"
	@$(RM) $(NAME)
	@$(RM) .norm_checked

# Rebuild everything
re: fclean all

# Norminette check
check_norm: .norm_checked

.norm_checked: $(SRC) $(HEAD)
	@echo "$(YELLOW)Running norminette...$(RESET)"
	@OUTPUT=$$(norminette $(SRC) $(HEAD)); \
	ERRORS=$$(echo "$$OUTPUT" | grep -v ": OK!"); \
	if [ -z "$$ERRORS" ]; then \
		echo "$(GREEN)SUCCESS: All files passed norminette!$(RESET)"; \
		touch .norm_checked; \
	else \
		echo "$(RED)ERROR: Norminette found norm violations!$(RESET)"; \
		echo "$$ERRORS"; \
	fi

# Bonus build (enables minimap + mouse)
bonus: CFLAGS += -DBONUS
bonus: fclean build
	@echo "$(GREEN)Built BONUS variant (minimap + mouse + doors enabled).$(RESET)"

# Ensure these rules are treated as targets
.PHONY: all build clean fclean re check_norm run debug bonus run_bonus debug_bonus
