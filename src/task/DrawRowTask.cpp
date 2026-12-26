/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   DrawRowTask.cpp                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jpceia <joao.p.ceia@gmail.com>             +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2022/03/11 16:38:36 by jpceia            #+#    #+#             */
/*   Updated: 2022/03/14 12:50:58 by jpceia           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "profile/Profiler.hpp"
#include "task/DrawRowTask.hpp"

DrawRowTask::DrawRowTask(Scenario& scenario, int i, const std::vector<int>& columns, int antialias) :
    _scenario(scenario), _i(i), _columns(columns), _antialias(antialias)
{
}

void DrawRowTask::run()
{
    profile::Work work(_antialias > 1 ? profile::ANTIALIAS : profile::SAMPLES);
    if (_antialias > 1)
        profile::count<profile::ANTIALIASED_PIXELS>(_columns.size());
    // every task owns different pixels of the buffer: no lock needed
    for (std::size_t k = 0; k < _columns.size(); ++k)
    {
        int j = _columns[k];
        _scenario.setPixel(_i, j, _scenario.raytrace_pixel(_i, j, _antialias));
    }
}
