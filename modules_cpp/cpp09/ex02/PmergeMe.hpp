
#pragma once

#include <deque>
#include <vector>

class PmergeMe
{
	private:
		std::vector<int>	_vec;
		std::deque<int>		_deq;
		std::size_t			_started_at;

	public:
		PmergeMe(void);
		PmergeMe(const int &argc, char **argv);
		PmergeMe(const PmergeMe &cpy);
		const PmergeMe &operator=(const PmergeMe &cpy);

		void	run(void);
};
