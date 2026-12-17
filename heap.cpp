#include <iostream>
#include <vector>
#include <random>

template <typename T>
std::ostream& operator<<(std::ostream& out, std::vector<typename T> array)
{
	for (const auto& t : array)
		out << t << ',' << ' ';
	return out << '\n';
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

template <class DataType, class Comp = std::less<typename DataType>>
class Heap
{
	std::vector<DataType> _data;

public:
	Heap() = default;
	~Heap() = default;

	void insert(const DataType& value)
	{
		size_t currentIndex = _data.size();
		_data.push_back(value);
		_trickleUp(currentIndex);
	}

	DataType remove()
	{
		DataType result = _data[0];
		_data[0] = _data.back();
		_data.pop_back();

		_trickleDown(0);
		return result;
	}

	bool empty() const
	{
		return _data.empty();
	}

private:
	void _trickleUp(size_t index)
	{
		if (index == 0)
			return;
		Comp comp;

		size_t parentIndex = (index - 1) / 2;
		while (comp(_data[parentIndex], _data[index]))
		{
			std::swap(_data[parentIndex], _data[index]);
			if (parentIndex == 0)
				return;

			index = parentIndex;
			parentIndex = (parentIndex - 1) / 2;
		}
	}
	
	void _trickleDown(size_t index)
	{
		size_t left = index * 2 + 1;
		size_t right = index * 2 + 2;
		Comp comp;
		while (true)
		{
			if (left >= _data.size())
				return;

			size_t biggerIndex = right < _data.size() && comp(_data[left], _data[right])
				? right
				: left;

			if (!comp(_data[index], _data[biggerIndex]))
				break;

			std::swap(_data[index], _data[biggerIndex]);
			index = biggerIndex;

			left = index * 2 + 1;
			right = index * 2 + 2;
		}
	}
};

int main(int argc, char* argv[])
{
	//std::vector<int> input = generateRandomVector(30, 1, 100);
	std::vector<int> input{ 19, 60, 96, 2, 7, 38, 79, 93, 94, 2 };
	//std::vector<int> input{ 19, 60, 96, 2, 7, 38, 79, 93, 94, 2, 46, 4, 94, 27, 27, 6, 56, 25, 46, 30, 64, 88, 86, 21, 21, 1, 21, 39, 7, 83 };
	Heap<int, std::greater<int>> heap;
	for (auto& i : input)
		heap.insert(i);


	while (!heap.empty())
		std::cout << heap.remove() << std::endl;

	return 0;
}
