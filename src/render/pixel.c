/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pixel.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dbomfim- <dbomfim-@student.42lausanne.c    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/15 12:00:00 by aalvarad          #+#    #+#             */
/*   Updated: 2026/12/14 12:00:00 by dbomfim-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

/*
** put_pixel — writes one pixel in an image buffer (NOT on the screen).
** Pixels outside the image are ignored (walls very close give negative or
** too big rows). line_length is in bytes and may include padding: never
** replace it with width * 4.
*/
void	put_pixel(t_image *image, int x, int y, int color)
{
	char	*dst;

	if (x < 0 || y < 0 || x >= image->width || y >= image->height)
		return ;
	dst = image->addr + y * image->line_length
		+ x * (image->bits_per_pixel / 8);
	*(unsigned int *)dst = color;
}

/*
** get_texture_pixel — reads the color of one texel of a texture.
** Same address formula as put_pixel, but we read instead of write.
** Outside the texture -> 0 (black), never a read outside the buffer.
*/
int	get_texture_pixel(t_image *texture, int x, int y)
{
	char	*src;

	if (x < 0 || y < 0 || x >= texture->width || y >= texture->height)
		return (0);
	src = texture->addr + y * texture->line_length
		+ x * (texture->bits_per_pixel / 8);
	return (*(unsigned int *)src);
}
