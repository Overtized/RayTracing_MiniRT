/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   tranform_cam.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mchanlia <mchanlia@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/29 12:16:10 by mchanlia          #+#    #+#             */
/*   Updated: 2026/04/01 14:42:47 by mchanlia         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "includes.h"

t_camera	*camera_rotate_y(t_camera *cam, float angle)
{
	float	rad;
	float	old_x;
	float	old_z;

	rad = angle * (M_PI / 180.0);
	old_x = cam->orientation.p.x;
	old_z = cam->orientation.p.z;
	cam->orientation.p.x = old_x * cos(rad) + old_z * sin(rad);
	cam->orientation.p.z = -old_x * sin(rad) + old_z * cos(rad);
	cam->orientation = normalize_vector(cam->orientation);
	return (cam);
}

static t_point	rotate_around_axis(t_point v, t_point axis, float rad)
{
	float	c;
	float	s;
	float	dot;
	t_point	cross;

	c = cosf(rad);
	s = sinf(rad);
	dot = tupple_dot_product(axis, v);
	cross = cross_product(axis, v);
	return (make_vector(
			v.p.x * c + cross.p.x * s + axis.p.x * dot * (1.0f - c),
			v.p.y * c + cross.p.y * s + axis.p.y * dot * (1.0f - c),
			v.p.z * c + cross.p.z * s + axis.p.z * dot * (1.0f - c),
			0));
}

t_camera	*camera_rotate_x(t_camera *cam, float angle)
{
	float	rad;
	t_point	forward;
	t_point	right;
	t_point	world_up;
	t_point	next;

	rad = angle * (M_PI / 180.0);
	world_up = make_vector(0, 1, 0, 0);
	forward = normalize_vector(cam->orientation);
	right = normalize_vector(cross_product(world_up, forward));
	next = normalize_vector(rotate_around_axis(forward, right, rad));
	if (next.p.y > 0.99 || next.p.y < -0.99)
		return (cam);
	cam->orientation = next;
	return (cam);
}

t_camera	*camera_rotate_z(t_camera *cam, float angle)
{
	float		rad;
	t_matrix	roll_mat;
	t_matrix	new_transform;

	rad = angle * (M_PI / 180.0);
	roll_mat = rotate_z(rad);
	multiply_matrices(&cam->tranform, &roll_mat, &new_transform);
	cam->tranform = new_transform;
	invert_matrix(&cam->tranform, &cam->inv_tranform);
	return (cam);
}

t_camera	*reset_camera_position(t_camera *cam)
{
	cam->pos = cam->og_pos;
	cam->orientation = cam->og_orient;
	return (cam);
}

t_camera	*camera_translate(t_camera *cam, float forward_amt,
		float right_amt, float up_amt)
{
	t_point	forward;
	t_point	right;
	t_point	world_up;

	world_up = make_vector(0, 1, 0, 0);
	forward = normalize_vector(cam->orientation);
	right = normalize_vector(cross_product(world_up, forward));
	cam->pos.p.x += forward.p.x * forward_amt
		+ right.p.x * right_amt + world_up.p.x * up_amt;
	cam->pos.p.y += forward.p.y * forward_amt
		+ right.p.y * right_amt + world_up.p.y * up_amt;
	cam->pos.p.z += forward.p.z * forward_amt
		+ right.p.z * right_amt + world_up.p.z * up_amt;
	return (cam);
}
