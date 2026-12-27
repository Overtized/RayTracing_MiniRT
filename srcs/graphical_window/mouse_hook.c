#include "includes.h"

int	mouse_press(int button, int x, int y, void *param)
{
	t_vars	*vars;

	vars = (t_vars *)param;
	if (button == 1)
	{
		vars->mouse_down = !vars->mouse_down;
		if (vars->mouse_down)
		{
			vars->mouse_x = x;
			vars->mouse_y = y;
		}
		else
		{
			vars->step = 1;
			vars->need_redraw = true;
		}
	}
	return (0);
}

//int	mouse_release(int button, int x, int y, void *param)
//{
//	t_vars	*vars;

//	(void)x;
//	(void)y;
//	vars = (t_vars *)param;
//	if (button == 1 && vars->mouse_down)
//	{
//		vars->mouse_down = false;
//		vars->step = 1;
//		vars->need_redraw = true;
//	}
//	return (0);
//}

int	mouse_move(int x, int y, void *param)
{
	t_vars	*vars;
	int		dx;
	int		dy;

	vars = (t_vars *)param;
	if (!vars->mouse_down)
		return (0);
	dx = x - vars->mouse_x;
	dy = y - vars->mouse_y;
	if (abs(dx) < MOUSE_DEADZONE && abs(dy) < MOUSE_DEADZONE)
		return (0);
	vars->mouse_x = x;
	vars->mouse_y = y;
	camera_rotate_y(vars->scene->camera, dx * MOUSE_SENS);
	camera_rotate_x(vars->scene->camera, dy * MOUSE_SENS);
	compute_basics_cam(vars->scene->camera);
	compute_pixel_size(vars->scene->camera);
	vars->step = 4;
	vars->need_redraw = true;
	return (0);
}