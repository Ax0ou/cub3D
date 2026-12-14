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
** rotate_vec — rotates v by the angle whose cos / sin are given.
**   rotation matrix:  x' = x * cos(a) - y * sin(a)
**                     y' = x * sin(a) + y * cos(a)
** The old x is saved first: y' needs the x from BEFORE the rotation.
*/
static void	rotate_vec(t_vec *v, double cos_a, double sin_a)
{
	double	old_x;

	old_x = v->x;
	v->x = v->x * cos_a - v->y * sin_a;
	v->y = old_x * sin_a + v->y * cos_a;
}

/*
** rotate_player — rotates dir AND plane by angle (radians).
** Both turn by the same angle, so plane stays perpendicular to dir and
** keeps its length: the field of view never changes.
** y grows DOWNWARDS, so a positive angle turns clockwise on the map
** (north -> east): to the RIGHT.
*/
void	rotate_player(t_game *game, double angle)
{
	double	cos_a;
	double	sin_a;

	cos_a = cos(angle);
	sin_a = sin(angle);
	rotate_vec(&game->player.dir, cos_a, sin_a);
	rotate_vec(&game->player.plane, cos_a, sin_a);
}

/*
** update_player — applies every held key, once per frame.
** frame_time (seconds) turns the speeds per second into this frame's step.
**   forward / backward : along dir
**   strafe right       : along (-dir.y, dir.x), dir turned 90 degrees to
**                        the right (same direction as plane, see DV-05);
**                        strafe left is the opposite
**   turn right / left  : rotate_player(+turn / -turn)
** Each key is an independent "if": several keys held = moves added.
*/
void	update_player(t_game *game, double frame_time)
{
	t_player	*p;
	t_keys		*keys;
	double		step;
	double		turn;

	p = &game->player;
	keys = &game->keys;
	step = MOVE_SPEED * frame_time;
	turn = ROT_SPEED * frame_time;
	if (keys->forward)
		move_player(game, p->dir.x * step, p->dir.y * step);
	if (keys->backward)
		move_player(game, -p->dir.x * step, -p->dir.y * step);
	if (keys->strafe_right)
		move_player(game, -p->dir.y * step, p->dir.x * step);
	if (keys->strafe_left)
		move_player(game, p->dir.y * step, -p->dir.x * step);
	if (keys->turn_right)
		rotate_player(game, turn);
	if (keys->turn_left)
		rotate_player(game, -turn);
}
