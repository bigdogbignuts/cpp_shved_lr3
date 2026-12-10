#include <pch.h>
#include <gtest/gtest.h>
#include <algorithm>
#include <functional>
#include <random>
#include <string>
#include <vector>

#include "sort.h"

// Хелпер-сверка нашего sort с std::sort
template<typename T, typename Compare>
void checkSort(std::vector<T> data, Compare comp){
	// Эталон
	std::vector<T> expected = data;
	std::sort(expected.begin(), expected.end(), comp);

	// Наша сортировка
	sort(data.data(), data.data() + data.size(), comp);

	// Проверяем что совпало
	EXPECT_EQ(data, expected);
}

// Хелпер-генератор случайных чисел
std::vector<int> randomInts(int count, int max_value){
	std::mt19937 rng(42);
	std::uniform_int_distribution<int> dist(0, max_value);
	std::vector<int> v(count);
	for (int i=0; i<count; ++i) v[i] = dist(rng);
	return v;
}

// Хелпер-генератор случайных строк len(1..8)
std::vector<std::string> randomStrings(int count){
	std::mt19937 rng(7);
	std::uniform_int_distribution<int> len(1, 8);
	std::uniform_int_distribution<int> letter('a', 'z');
	std::vector<std::string> v(count);
	for (int i=0; i<count; ++i){
		int n = len(rng);
		for (int k=0; k<n; ++k) v[i] += (char)letter(rng);
	}
	return v;
}





// Тест: пустой диапазон
TEST(SortTest, Empty) {
	int data[] = {5};
	// first == last: сортировать нечего, массив не трогаем
	sort(data, data, std::less<int>());
	EXPECT_EQ(data[0], 5);

	// Пустой вектор (указатели могут быть NULL)
	checkSort(std::vector<int>(), std::less<int>());
}

// Тест: один элемент
TEST(SortTest, SingleElement) {
	checkSort(std::vector<int>{ 42 }, std::less<int>());
}

// Тест: случайные числа
TEST(SortTest, RandomInts) {
	checkSort(randomInts(1000, 1000000), std::less<int>());
}

// Тест: сортированные данные
TEST(SortTest, AlreadySorted) {
	std::vector<int> v(1000);
	for (int i=0; i<1000; ++i) v[i] = i;
	checkSort(v, std::less<int>());
}

// Тест: перевернутые данные
TEST(SortTest, Reversed) {
	std::vector<int> v(1000);
	for (int i=0; i<1000; ++i) v[i] = 1000-i;
	checkSort(v, std::less<int>());
}

// Тест: одинаковые элементы
TEST(SortTest, AllEqual) {
	checkSort(std::vector<int>(1000, 7), std::less<int>());
}

// Тест: много повторов
TEST(SortTest, ManyDuplicates) {
	checkSort(randomInts(1000, 4), std::less<int>());
}

// Тест: размеры от 0 до 100
TEST(SortTest, AllSmallSizes) {
	for (int n=0; n<=100; ++n) checkSort(randomInts(n, 50), std::less<int>());
}

// Тест: строки
TEST(SortTest, Strings) {
	// Создаем массив
	std::vector<std::string> v = { "pear", "apple", "orange", "banana", "apple" };
	
	// Сортируем
	sort(v.data(), v.data() + v.size(), std::less<std::string>());
	
	// Создаем эталон
	std::vector<std::string> expected = { "apple", "apple", "banana", "orange", "pear" };
	
	// Проверяем массив == эталон
	EXPECT_EQ(v, expected);
	
	// Много случайных строк с повторами
	checkSort(randomStrings(2000), std::less<std::string>());
}

// Тест: компаратор
TEST(SortTest, Comparator) {
	// Сорт по убыванию
	checkSort(randomInts(1000, 1000), std::greater<int>());

	// Сорт по длине
	auto byLength = [](const std::string& a, const std::string& b){ return a.size() < b.size(); };
	std::vector<std::string> v = randomStrings(500);
	sort(v.data(), v.data() + v.size(), byLength);
	
	// Проверяем длины
	for (size_t i=1; i<v.size(); ++i) EXPECT_LE(v[i - 1].size(), v[i].size());
}

// Тест: гигантский массив
TEST(SortTest, MegaArray) {
	checkSort(randomInts(1000000, 1000000000), std::less<int>());
}

// Тест: сортировка вставками
TEST(SortTest, InsertionSort) {
	std::vector<int> v = {5, 2, 4, 1, 3};
	insertionSort(v.data(), v.data() + v.size(), std::less<int>());
	std::vector<int> expected = {1, 2, 3, 4, 5};
	EXPECT_EQ(v, expected);
}
