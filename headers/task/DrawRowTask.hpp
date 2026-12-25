/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   DrawRowTask.hpp                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jpceia <joao.p.ceia@gmail.com>             +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2022/03/11 16:36:08 by jpceia            #+#    #+#             */
/*   Updated: 2022/03/14 12:51:18 by jpceia           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef DRAWROWTASK_HPP
# define DRAWROWTASK_HPP

# include <vector>
# include "Scenario.hpp"
# include "task/Task.hpp"

// Raytraces a set of pixels of one row
class DrawRowTask : public Task
{
public:
    DrawRowTask(Scenario& scenario, int i, const std::vector<int>& columns,
        int antialias = 1);
    void run();

private:
    Scenario& _scenario;
    int _i;
    std::vector<int> _columns;
    int _antialias;
};

#endif
