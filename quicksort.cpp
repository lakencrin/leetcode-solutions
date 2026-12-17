#include <vector>
#include <algorithm>
#include <random>
#include <iostream>

template <typename T>
std::ostream& operator<<(std::ostream& out, std::vector<typename T> array)
{
	for (const auto& t : array)
		out << t << ',' << ' ';
	return out << '\n';
}

std::vector<int>::iterator partition(std::vector<int>& array, int pivot)
{
	int const left = 0;
	int const right = array.size() - 1;
	int leftIndex = left - 1;
	int rightIndex = right + 1;
	while (true)
	{
		while (leftIndex < static_cast<std::make_signed_t<size_t>>(array.size()) && array[++leftIndex] < pivot);
		while (rightIndex >= 0 && array[--rightIndex] > pivot);

		if (leftIndex >= rightIndex)
			break;

		std::swap(array[leftIndex], array[rightIndex]);
	}
	return array.begin() + leftIndex;
}

void quicksort(std::vector<int>& array)
{
}


std::vector<int> generateRandomVector(int size, int min = 1, int max = 1000)
{
	std::vector<int> result;
	result.reserve(size);

	std::random_device rd;
	std::mt19937_64 engine{ rd() };
	std::uniform_int_distribution<> randomGenerator{ min, max };
	
	for (int i = 0; i < size; ++i)
		result.push_back(randomGenerator(engine));

	return result;
}

int main(int argc, char* argv[])
{
	//std::vector<int> input = generateRandomVector(30, 1, 100);
	std::vector<int> input{ 19, 60, 96, 2, 7, 38, 79, 93, 94, 2 };
	//std::vector<int> input{ 19, 60, 96, 2, 7, 38, 79, 93, 94, 2, 46, 4, 94, 27, 27, 6, 56, 25, 46, 30, 64, 88, 86, 21, 21, 1, 21, 39, 7, 83 };
	std::cout << input;

	partition(input, 50);
	
	std::cout << input;

	return 0;
}
