#include <algorithm>
#include <chrono>
#include <cstdio>
#include <cstdlib>
#include <fstream>
#include <functional>
#include <iomanip>
#include <random>
#include <vector>

#define INS_THR 2
#include "sort.h"

// Тестируемые размеры массивов от-до
const int MIN_N = 2;
const int MAX_N = 300;

// Сортируемые элементы за прогон
const int ELEMENTS_PER_RUN = 200000;

// Прогоны
const int RUNS = 7;

// Замерятор
template<typename SortFunc>
double timeRun(const std::vector<int>& pool, int n, SortFunc sortFunc){
	// Сортируемые данные
	std::vector<int> work = pool;
	
	// Кол-во прогонов
	int count = (int)pool.size() / n;

	// Секундомер вкл
	auto start = std::chrono::steady_clock::now();
	
	// Сортируем!
	for (int k=0; k<count; ++k){
		int* first = work.data() + k*n;
		sortFunc(first, first + n);
	}
	
	// Секундомер выкл
	auto stop = std::chrono::steady_clock::now();

	// Санити-чек: отсортировалось?
	for (int k=0; k<count; ++k){
		if (!std::is_sorted(work.begin() + k*n, work.begin() + (k+1)*n)){
			std::fprintf(stderr, "не отсортировалось, n=%d\n", n);
			std::exit(1);
		}
	}

	// Считаем замер в наносек
	double ns = std::chrono::duration<double, std::nano>(stop-start).count();
	
	// Делим наносеки на прогоны
	return ns / count;
}

// Медиана из прогонов
template<typename SortFunc>
double measure(const std::vector<int>& pool, int n, SortFunc sortFunc){
	// Прогрев
	timeRun(pool, n, sortFunc);
	
	// Массив с результатами
	std::vector<double> times;
	
	// Прогоняем-замеряем
	for (int r=0; r<RUNS; ++r) times.push_back(timeRun(pool, n, sortFunc));
	
	// Сортируем результаты
	std::sort(times.begin(), times.end());
	
	// Возвращаем медиану
	return times[RUNS/2];
}

int main(){
	// Открываем CSV
	std::ofstream out("bench.csv");
	if (!out) {
		std::fprintf(stderr, "couldn't open bench.csv\n");
		return 1;
	}

	// Сборка, компилятор, режим
	#if defined(_MSC_VER)
		out << "# compiler: MSVC " << _MSC_VER << "\n";
	#elif defined(__GNUC__)
		out << "# compiler: GCC " << __VERSION__ << "\n";
	#endif
	
	// Дебаг?
	#ifdef NDEBUG
		out << "# build: Release\n";
	#else
		out << "# build: Debug\n";
	#endif
	
	// Описание того что замеряем вообще

	out << "# runs: " << RUNS << " (median), elements: " << ELEMENTS_PER_RUN << "\n";
	out << "# unit: nanoseconds, data: rand int\n";
	out << "n,quick_ns,insertion_ns\n";

	// Задаём сид рандом генератора
	std::mt19937 rng(12345);
	std::uniform_int_distribution<int> dist(0, 1000000);

	// Проверяем размеры массива от min до max
	for (int n=MIN_N; n<=MAX_N; n += (n<100 ? 1 : 10)){
		// Кол-во элем в массиве
		int count = ELEMENTS_PER_RUN / n;
		
		// Генерируем массив случайных данных
		std::vector<int> pool(count*n);
		for (int& x : pool) x = dist(rng);

		// Квиксорт (нс)
		double quick = measure(pool, n, [](int* f, int* l){ sort(f, l, std::less<int>()); });
		
		// Вставки (нс)
		double ins = measure(pool, n, [](int* f, int* l){ insertionSort(f, l, std::less<int>()); });

		// Строку в CSV
		out << n << "," << quick << "," << ins << "\n";
		
		// Прогресс в консоль
		std::printf("n=%d: quick %.2f ns, insertion %.2f ns\n", n, quick, ins);
	}

	// Закрываем файл
	out.close();
	
	// Прощаемся
	std::printf("saved bench.csv\n");
	
	// Выключаем свет
	return 0;
}
