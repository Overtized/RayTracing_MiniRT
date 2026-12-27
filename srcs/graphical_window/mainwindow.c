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

static void	render_loop(t_vars *mlx)
{
	if (mlx->need_redraw)
	{
		if (mlx->img.img)
			mlx_destroy_image(mlx->mlx, mlx->img.img); // if image exist destroy it before replacing it with the new one
		if (!create_image(&(mlx)->img, mlx, mlx->scene)) // main func
		{
			mlx->error = true;
			mlx_loop_end(mlx->mlx);
			return ;
		}
		mlx->need_redraw = false;
	}
	return ;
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
