/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cu_inter.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mchanlia <mchanlia@42.student.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/27 10:57:00 by mchanlia          #+#    #+#             */
/*   Updated: 2026/12/27 10:57:00 by mchanlia         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "miniRT.h"

static void	swap_doubles(double *a, double *b)
{
	double	tmp;

	tmp = *a;
	*a = *b;
	*b = tmp;
}

static void	check_axis(double origin, double direction, double *t)
{
	double	tmin_num;
	double	tmax_num;

	tmin_num = (-1.0 - origin);
	tmax_num = (1.0 - origin);
	if (fabs(direction) >= P_EPS)
	{
		t[0] = tmin_num / direction;
		t[1] = tmax_num / direction;
	}
	else
	{
		t[0] = tmin_num * INFINITY;
		t[1] = tmax_num * INFINITY;
	}
	if (t[0] > t[1])
		swap_doubles(&t[0], &t[1]);
}

static double	max3(double a, double b, double c)
{
	double	res;

	res = a;
	if (b > res)
		res = b;
	if (c > res)
		res = c;
	return (res);
}

static double	min3(double a, double b, double c)
{
	double	res;

	res = a;
	if (b < res)
		res = b;
	if (c < res)
		res = c;
	return (res);
}

bool	cu_inter(double *det, t_ray *ray, t_object *obj, t_it **it_list)
{
	double	xt[2];
	double	yt[2];
	double	zt[2];
	double	t[2];
	t_it	*new;

	(void)det;
	check_axis(ray->og.p.x, ray->dir.p.x, xt);
	check_axis(ray->og.p.y, ray->dir.p.y, yt);
	check_axis(ray->og.p.z, ray->dir.p.z, zt);
	t[0] = max3(xt[0], yt[0], zt[0]);
	t[1] = min3(xt[1], yt[1], zt[1]);
	if (t[0] > t[1])
		return (true);
	new = malloc(sizeof(t_it));
	if (!new)
		return (write_err("cube intersect malloc failure\n"), false);
	new->obj = obj;
	new->count = 2;
	new->t[0] = t[0];
	new->t[1] = t[1];
	return (sort_internal_t(new), add_intersection(it_list, new), true);
}
