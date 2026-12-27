/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   create_image.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mchanlia <mchanlia@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/04 19:36:49 by lchiche           #+#    #+#             */
/*   Updated: 2026/07/16 05:56:22 by mchanlia         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "includes.h"

static int	color_to_hex(t_color c)
{
	int	r;
	int	g;
	int	b;

	r = (int)(c.r * 255.99);
	if (r > 255)
		r = 255;
	if (r < 0)
		r = 0;
	g = (int)(c.g * 255.99);
	if (g > 255)
		g = 255;
	if (g < 0)
		g = 0;
	b = (int)(c.b * 255.99);
	if (b > 255)
		b = 255;
	if (b < 0)
		b = 0;
	return (r << 16 | g << 8 | b);
}

static void	camera_ray(t_camera *cam, double x, double y, t_ray *ray)
{
	double	world_x;
	double	world_y;
	t_point	pixel_c;
	t_point	pixel_w_sp;
	t_point	origin_w_sp;

	world_x = cam->half_width - x * cam->pixel_size;
	world_y = cam->half_height - y * cam->pixel_size;
	pixel_c = make_point(world_x, world_y, -1, 0);
	pixel_w_sp = multiply_m_by_m(&cam->inv_tranform, pixel_c);
	origin_w_sp = multiply_m_by_m(&cam->inv_tranform, make_point(0, 0, 0, 0));
	ray->og = origin_w_sp;
	ray->dir = normalize_vector(sub_two_points(pixel_w_sp, origin_w_sp));
}

static bool	sample_pixel(t_thread_data *d, int x, int y, t_color *out)
{
	t_ray	ray;
	t_color	tmp;
	int		i;
	int		j;
	int		n;

	n = 1;
	if (d->step == 1)
		n = 2; // 2x2 = 4 rays per pixel (set to 3 for 9, 4 for 16)
	reset_color(out);
	ray = create_ray(make_point(0, 0, 0, GREEN), make_vector(0, 0, 0, GREEN));
	j = -1;
	while (++j < n)
	{
		i = -1;
		while (++i < n)
		{
			reset_color(&tmp);
			camera_ray(d->scene->camera,
				x + (i + 0.5) / n, y + (j + 0.5) / n, &ray);
			if (ray.error || !color_at(d->scene, &ray, &tmp))
				return (false);
			out->r += tmp.r;
			out->g += tmp.g;
			out->b += tmp.b;
		}
	}
	out->r /= (n * n);
	out->g /= (n * n);
	out->b /= (n * n);
	return (true);
}

static void	put_block(t_data *img, int x, int y, int step, int color)
{
	int	i;
	int	j;

	j = -1;
	while (++j < step && y + j < WINDOW_Y)
	{
		i = -1;
		while (++i < step && x + i < WINDOW_X)
			put_one_pixel(img, x + i, y + j, color);
	}
}

static void	*render_chunk(void *arg)
{
	t_thread_data	*d;
	int				x;
	int				y;
	t_color			color;

	d = (t_thread_data *)arg;
	d->error = false;
	y = d->y_start;
	while (y < d->y_end)
	{
		x = 0;
		while (x < WINDOW_X)
		{
			if (!sample_pixel(d, x, y, &color))
			{
				d->error = true;
				return (NULL);
			}
			put_block(d->img, x, y, d->step, color_to_hex(color));
			x += d->step;
		}
		y += d->step;
	}
	return (NULL);
}

static bool	fill_image(t_data *img, t_scene *scene, int step)
{
	pthread_t		threads[NUM_THREADS];
	t_thread_data	data[NUM_THREADS];
	int				i;
	int				rows;
	bool			ok;

	rows = WINDOW_Y / NUM_THREADS;
	i = -1;
	while (++i < NUM_THREADS)
	{
		data[i].img = img;
		data[i].scene = scene;
		data[i].y_start = i * rows;
		data[i].step = step;
		if (i == NUM_THREADS - 1)
			data[i].y_end = WINDOW_Y;
		else
			data[i].y_end = (i + 1) * rows;
		if (pthread_create(&threads[i], NULL, render_chunk, &data[i]) != 0){
			while (--i >= 0)
				pthread_join(threads[i], NULL);
			return (write_err("pthread_create failure\n"), false);
		}
	}
	ok = true;
	i = -1;
	while (++i < NUM_THREADS)
	{
		pthread_join(threads[i], NULL);
		if (data[i].error)
			ok = false;
	}
	return (ok);
}

bool	create_image(t_data *img, t_vars *vars, t_scene *scene)
{
	if (!scene || !scene->camera)
		return (write_err("Error: No camera found in scene.\n"), false);
	img->img = mlx_new_image(vars->mlx, WINDOW_X, WINDOW_Y);
	if (!img || !img->img)
		return (write_err("mlx_new_image failure\n"), false);
	img->addr = mlx_get_data_addr(img->img, &img->bpp, &img->ll, &img->endian);
	if (!img || !img->addr)
		return (write_err("get_data_addr failure\n"), false);
	if (!fill_image(img, scene, vars->step))
		return (write_err("fill image failure\n"), false);
	mlx_put_image_to_window(vars->mlx, vars->win, vars->img.img, 0, 0);
	return (true);
}