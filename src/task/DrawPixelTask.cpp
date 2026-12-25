/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   DrawPixelTask.cpp                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jpceia <joao.p.ceia@gmail.com>             +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2022/03/11 16:38:36 by jpceia            #+#    #+#             */
/*   Updated: 2022/03/14 12:50:58 by jpceia           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

# include "task/DrawPixelTask.hpp"
# include "Scenario.hpp"
# include "task/Task.hpp"

DrawPixelTask::DrawPixelTask(Scenario& scenario, int i, int j, int antialias) :
        _scenario(scenario), _i(i), _j(j), _antialias(antialias)
{
}

void DrawPixelTask::run()
{
    // every task owns a different pixel of the buffer: no lock needed
    _scenario.setPixel(_i, _j, _scenario.raytrace_pixel(_i, _j, _antialias));
}
