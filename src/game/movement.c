/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   movement.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dbomfim- <dbomfim-@student.42lausanne.c    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/15 12:00:00 by aalvarad          #+#    #+#             */
/*   Updated: 2026/12/14 12:00:00 by dbomfim-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

/*
** is_walkable — 1 if the point (x, y) is inside a floor cell ('0').
** Walls, spaces (outside of the room) and points outside the map are
** refused. x < 0 is tested BEFORE the cast: (int)-0.5 gives 0, a valid
** column.
** (bonus AX-14 will add a margin around the player here)
*/
static int	is_walkable(t_scene *scene, double x, double y)
{
	if (x < 0 || y < 0)
		return (0);
	if ((int)x >= scene->map_width || (int)y >= scene->map_height)
		return (0);
	return (scene->map[(int)y][(int)x] == MAP_EMPTY);
}

/*
** move_player — tries to move the player by (dx, dy).
** x and y are tested SEPARATELY: walking diagonally into a wall, the
** blocked axis stops but the other one still moves, so the player slides
** along the wall instead of getting stuck. y is tested from the NEW x.
*/
void	move_player(t_game *game, double dx, double dy)
{
	t_vec	*pos;

	pos = &game->player.pos;
	if (is_walkable(&game->scene, pos->x + dx, pos->y))
		pos->x += dx;
	if (is_walkable(&game->scene, pos->x, pos->y + dy))
		pos->y += dy;
}

/*
** rotate_player — rotates dir AND plane by angle (radians).
** TODO (issue: game / movement)
**   rotation matrix:  x' = x * cos(a) - y * sin(a)
**                     y' = x * sin(a) + y * cos(a)
**   save the old x before computing y!
*/
void	rotate_player(t_game *game, double angle)
{
	(void)game;
	(void)angle;
}

/*
** update_player — applies every held key, once per frame.
**   forward / backward : along dir
**   strafe right       : along (-dir.y, dir.x), dir turned 90 degrees to
**                        the right (same direction as plane, see DV-05);
**                        strafe left is the opposite
** Each key is an independent "if": several keys held = moves added.
** TODO (issue: game / rotation)
**   turn    : rotate_player(+/- ROT_SPEED)
*/
void	update_player(t_game *game)
{
	t_player	*p;
	t_keys		*keys;

	p = &game->player;
	keys = &game->keys;
	if (keys->forward)
		move_player(game, p->dir.x * MOVE_SPEED, p->dir.y * MOVE_SPEED);
	if (keys->backward)
		move_player(game, -p->dir.x * MOVE_SPEED, -p->dir.y * MOVE_SPEED);
	if (keys->strafe_right)
		move_player(game, -p->dir.y * MOVE_SPEED, p->dir.x * MOVE_SPEED);
	if (keys->strafe_left)
		move_player(game, p->dir.y * MOVE_SPEED, -p->dir.x * MOVE_SPEED);
}
