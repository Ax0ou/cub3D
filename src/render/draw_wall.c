/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   draw_wall.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dbomfim- <dbomfim-@student.42lausanne.c    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/15 12:00:00 by aalvarad          #+#    #+#             */
/*   Updated: 2026/12/14 12:00:00 by dbomfim-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

/*
** compute_wall_slice — height and vertical position of the wall on screen.
**   line_height = WIN_HEIGHT / wall_dist: a wall 1 cell away fills the
**   screen height, 2 cells away half of it...
**   The slice is centered on the horizon (WIN_HEIGHT / 2), then clamped to
**   the screen: a very close wall is taller than the window.
**   wall_dist is kept above a tiny minimum so the division can never give
**   a value too big for an int.
*/
void	compute_wall_slice(t_ray *ray)
{
	if (ray->wall_dist < 0.0001)
		ray->wall_dist = 0.0001;
	ray->line_height = (int)(WIN_HEIGHT / ray->wall_dist);
	ray->draw_start = WIN_HEIGHT / 2 - ray->line_height / 2;
	if (ray->draw_start < 0)
		ray->draw_start = 0;
	ray->draw_end = WIN_HEIGHT / 2 + ray->line_height / 2;
	if (ray->draw_end >= WIN_HEIGHT)
		ray->draw_end = WIN_HEIGHT - 1;
}

/*
** texture_column — which column of the texture this ray shows.
** wall_x (in [0, 1[) is where the ray hit the wall, measured along the
** map axis (x grows to the east, y to the south). Looking at a SOUTH or a
** WEST face, that axis goes from the right to the left of the screen: the
** texture would be mirrored, so we flip its column.
** Checked with textures/test/ (letters + arrow): every face reads correctly.
*/
static int	texture_column(t_ray *ray, t_image *texture)
{
	int	tex_x;

	tex_x = (int)(ray->wall_x * texture->width);
	if (ray->side == SOUTH || ray->side == WEST)
		tex_x = texture->width - tex_x - 1;
	return (tex_x);
}

/*
** draw_wall_column — draws the textured wall slice of one screen column.
**   step    : how many texture rows we move for one screen row
**   tex_pos : texture row of the first drawn pixel. When the wall is taller
**             than the screen, draw_start was clamped to 0: we start lower
**             in the texture instead of at its top.
*/
void	draw_wall_column(t_game *game, t_ray *ray, int screen_x)
{
	t_image	*texture;
	int		tex_x;
	double	step;
	double	tex_pos;
	int		y;

	texture = &game->textures[ray->side];
	tex_x = texture_column(ray, texture);
	step = texture->height / (double)ray->line_height;
	tex_pos = (ray->draw_start - WIN_HEIGHT / 2 + ray->line_height / 2) * step;
	y = ray->draw_start;
	while (y <= ray->draw_end)
	{
		if (tex_pos >= texture->height)
			tex_pos = texture->height - 1;
		put_pixel(&game->frame, screen_x, y,
			get_texture_pixel(texture, tex_x, (int)tex_pos));
		tex_pos += step;
		y++;
	}
}
