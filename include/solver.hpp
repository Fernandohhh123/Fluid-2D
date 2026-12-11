#ifndef __SOLVER_HPP__
#define __SOLVER_HPP__

#include "grid.hpp"

namespace solver{
	void advection(Grid &grid, float delta_time);
} // namespace solver

#endif // __SOLVER_HPP__
