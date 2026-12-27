/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   mainwindow.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mchanlia <mchanlia@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/04 19:34:14 by lchiche           #+#    #+#             */
/*   Updated: 2026/07/16 05:51:55 by mchanlia         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "includes.h"

static bool	apply_keys(t_vars *mlx)
{
	static const int	keys[MOVE_KEYS_COUNT] = {
		W, S, A, D, Q, E, T, G, Y, H, R, F
	};
	int					i;
	bool				moved;

	moved = false;
	i = -1;
	while (++i < MOVE_KEYS_COUNT)
	{
		if (mlx->key_down[i] && mlx->tab_fct[keys[i]])
		{
			mlx->tab_fct[keys[i]](mlx);
			moved = true;
		}
	}
	return (moved);
}

static int	render_loop(t_vars *mlx)
{
	long	now;

	now = get_time_ms();
	if (now - mlx->last_render_ms >= MOVE_FRAME_MS && apply_keys(mlx))
	{
		mlx->step = 4;
		mlx->need_redraw = true;
		mlx->need_sharp = true;
		mlx->last_move_ms = now;
	}
	if (mlx->need_sharp && !mlx->need_redraw && !mlx->mouse_down)
	{
		if (now - mlx->last_move_ms >= SHARP_DELAY_MS)
		{
			mlx->need_sharp = false;
			mlx->step = 1;
			mlx->need_redraw = true;
		}
	}
	if (mlx->need_redraw)
	{
		if (mlx->step > 1 && now - mlx->last_render_ms < MOVE_FRAME_MS)
			return (0);
		mlx->last_render_ms = now;
		mlx->need_redraw = false;
		if (mlx->img.img)
			mlx_destroy_image(mlx->mlx, mlx->img.img);
		if (!create_image(&(mlx)->img, mlx, mlx->scene))
		{
			mlx->error = true;
			mlx_loop_end(mlx->mlx);
			return (0);
		}
	}
	return (0);
}

bool	mainwindow(t_scene *scene)
{
	t_vars	vars;

	ft_memset(&vars, 0, sizeof(t_vars));
	vars.mlx = mlx_init(); // init of the main mlx library pointer
	if (!vars.mlx)
		return (false);
	vars.need_redraw = true;
	vars.step = 1;
	vars.mouse_down = false;
	vars.need_sharp = false;
	vars.last_move_ms = 0;
	vars.last_render_ms = 0;
	vars.win = mlx_new_window(vars.mlx, WINDOW_X, WINDOW_Y, "MINI_RT 1500x750"); // init of the window with size parameter
	if (!vars.win)
		return (free(vars.mlx), false);
	vars.scene = scene;
	vars.error = false;
	mlx_loop_hook(vars.mlx, (int (*)(void))(void *)render_loop, &vars); // main loop trigger event function
	init_key_hook(&vars); // init of the hooks on keyboard press function
	mlx_loop(vars.mlx); // loop func
	if (vars.img.img)
		mlx_destroy_image(vars.mlx, vars.img.img); // safe cleaning and handling of graphical lib cleaning
	mlx_destroy_window(vars.mlx, vars.win);
	mlx_destroy_display(vars.mlx);
	free(vars.mlx);
	if (vars.error)
		return (false);
	return (true);
}
