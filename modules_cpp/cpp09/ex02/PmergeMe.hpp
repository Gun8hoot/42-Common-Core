
#pragma once

#include <deque>
#include <vector>
class PmergeMe
{
	private:
		std::vector<int>	_vec;
		std::deque<int>		_deq;

	public:
		PmergeMe(void);
		PmergeMe(const int &argc, const char **argv);
		PmergeMe(const PmergeMe &cpy);
		const PmergeMe &operator=(const PmergeMe &cpy);

		void	run(void);
};
