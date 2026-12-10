#pragma once

#include <stddef.h>
#include <utility>

// Граница задана заранее?
#ifndef INS_THR
	// Окей, тогда пусть будет 4
	#define INS_THR 4
#endif

template<typename T>
void swapElements(T& a, T& b);

template<typename T, typename Compare>
void insertionSort(T* first, T* last, Compare comp);

template<typename T, typename Compare>
T* partitionArray(T* first, T* last, Compare comp);

template<typename T, typename Compare>
void sort(T* first, T* last, Compare comp);

// Меняем местами a <-> b
template<typename T>
void swapElements(T& a, T& b){
	// Санити-чек: адреса разные?
	if (&a == &b) return;
	
	// Задаем мувом tmp = a
	T tmp(std::move(a));
	
	// Муваем b -> a
	a = std::move(b);
	
	// Муваем tmp -> b
	b = std::move(tmp);
}

// Сортировка вставками
template<typename T, typename Compare>
void insertionSort(T* first, T* last, Compare comp){
	// Санити-чек: заданный объем
	if (last-first <= 1) return;

	// Алгоритм сортировки вставками
	for (T* i=first+1; i<last; ++i){
		if (comp(*i, *(i-1))){
			T val(std::move(*i));
			T* j = i;
			do{
				*j = std::move(*(j-1));
				--j;
			}
			while (j > first && comp(val, *(j-1)));
			*j = std::move(val);
		}
	}
}

// Разбиение массива
template<typename T, typename Compare>
T* partitionArray(T* first, T* last, Compare comp){
	// Последний элем минус нулевой
	T* last_el = last-1;
	
	// Средний элем
	T* mid = first+(last-first)/2;

	// Средний идет перед первым?
	if (comp(*mid, *first)) swapElements(*first, *mid);
	
	// Последний идет перед первым?
	if (comp(*last_el, *first)) swapElements(*first, *last_el);
	
	// Последний идет перед средним?
	if (comp(*last_el, *mid)) swapElements(*mid, *last_el);

	// Прячем медиану в конец
	T* pivot = last_el-1;
	swapElements(*mid, *pivot);

	// Ставим i на первый элем
	T* i = first;
	
	// Ставим j на последний элем
	T* j = pivot;

	while (true){
		// Скан слева-направо
		while (comp(*(++i), *pivot)){}
		
		// Скан справа-налево
		while (comp(*pivot, *(--j))){}
		
		// Указатели пересеклись, уходим
		if (i >= j) break;
		
		// Меняем местами i и j
		swapElements(*i, *j);
	}

	// Достаём медиану из конца
	swapElements(*i, *pivot);
	
	// Отдаем указатель на медиану, чтобы продолжить сортировку
	return i;
}

// Квик-сорт
template<typename T, typename Compare>
void sort(T* first, T* last, Compare comp){
	// Санити-чек: элементы не NULL, идут не по порядку
	if (first == NULL || last == NULL || first >= last) return;

	// Санити-чек: кол-во элементов подходит для квиксорта
	while (last-first > INS_THR){
		// Разбиваем массив, ищем медиану
		T* pivot = partitionArray(first, last, comp);

		// Проверка на наименьшую половину
		if (pivot-first < last-(pivot+1)){
			// Сортируем левую...
			sort(first, pivot, comp);
			
			// Перекидываем на правую
			first = pivot+1;
		}else{
			// Сортируем правую...
			sort(pivot+1, last, comp);
			
			// Перекидываем на левую
			last = pivot;
		}
	}

	// Мало элементов, сортируем вставками
	insertionSort(first, last, comp);
}