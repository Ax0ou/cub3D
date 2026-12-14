/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init_graphics.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dbomfim- <dbomfim-@student.42lausanne.c    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/15 12:00:00 by aalvarad          #+#    #+#             */
/*   Updated: 2026/12/14 12:00:00 by dbomfim-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

/*
** init_graphics — loads the 4 textures, opens the window and creates the
** frame image we draw in. Returns 1 on success, 0 on error.
** The textures are loaded BEFORE the window: a bad .xpm stops the program
** without ever opening a window, with its own explicit message.
** On error we free nothing here: game was zeroed in main, so destroy_game()
** (called by exit_error) only frees what was really created.
** We NEVER use mlx_pixel_put: too slow. We write in frame.addr then send
** the whole image with mlx_put_image_to_window once per frame.
*/
int	init_graphics(t_game *game)
{
	t_image	*frame;

	game->mlx = mlx_init();
	if (!game->mlx)
		return (0);
	if (!load_textures(game))
		exit_error(game, "texture is not a valid .xpm file");
	game->window = mlx_new_window(game->mlx, WIN_WIDTH, WIN_HEIGHT,
			WIN_TITLE);
	if (!game->window)
		return (0);
	frame = &game->frame;
	frame->ptr = mlx_new_image(game->mlx, WIN_WIDTH, WIN_HEIGHT);
	if (!frame->ptr)
		return (0);
	frame->addr = mlx_get_data_addr(frame->ptr, &frame->bits_per_pixel,
			&frame->line_length, &frame->endian);
	if (!frame->addr)
		return (0);
	frame->width = WIN_WIDTH;
	frame->height = WIN_HEIGHT;
	return (1);
}

/*
** load_texture — loads ONE .xpm into texture, same pixel access as the frame.
** mlx_xpm_file_to_image fills width / height itself. Returns 0 if the file
** is not a valid xpm.
*/
static int	load_texture(void *mlx, t_image *texture, char *path)
{
	texture->ptr = mlx_xpm_file_to_image(mlx, path, &texture->width,
			&texture->height);
	if (!texture->ptr)
		return (0);
	texture->addr = mlx_get_data_addr(texture->ptr,
			&texture->bits_per_pixel, &texture->line_length,
			&texture->endian);
	if (!texture->addr)
		return (0);
	return (1);
}

/*
** load_textures — loads the 4 .xpm walls into game->textures[NORTH..EAST].
** Returns 1 on success, 0 on error.
** The parser already checked that each file exists and ends with .xpm:
** only MLX can tell if the content is a valid xpm. On error, the textures
** already loaded are freed by destroy_game (called by exit_error).
*/
int	load_textures(t_game *game)
{
	int	side;

	side = 0;
	while (side < SIDE_COUNT)
	{
		if (!load_texture(game->mlx, &game->textures[side],
				game->scene.texture_paths[side]))
			return (0);
		side++;
	}
	return (1);
}
