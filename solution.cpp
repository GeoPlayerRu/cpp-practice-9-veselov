/*
 * Вариант 5.
 * Определить комбинированный (структурный) тип для представления информации
 * по горным вершинам, состоящей из названия вершины, ее высоты, стране
 * местонахождения, типе горы (вулканическая, складчатая, платообразная и др.).
 * Ввести информацию по 20 вершинам. Вывести среднее значение высот всех 20
 * вершин. Затем вывести информацию, отсортированную по возрастанию высоты
 * вершины (рационально переставлять все поля структуры разом). Вывести сведения
 * по странам местонахождения 3-х восьмитысячников. Реализовать функцию
 * изменения данных горной вершины по ее высоте, а не по названию. В отдельный
 * массив поместить все горные вершины в одной стране (страну вводить с
 * клавиатуры). Реализовать вывод отфильтрованных данных в виде оберточной
 * функции.
 */

#include <clocale>
#include <fstream>
#include <cstring>
#include <iostream>

using namespace std;

enum MountainType {
	FOLD,
	TEUTONIC_UPLIFT,
	STRATOVOLCANO,
	PLATEU,
	SHIELD_VOLCANO,
};

struct Peak {
	char name[20];
	char country[20];
	MountainType kind;
	int height;
};

struct PeakArray {
	Peak* peaks;
	int size;
};
void transform_by_height(PeakArray peaks, Peak (*transformer) (Peak),int height);

PeakArray init_peaks();

void print_countries(Peak peak);

bool cmp_height(Peak first, Peak s);

void swap_peaks(Peak* peak_a, Peak* peak_b);

PeakArray filter_peaks(PeakArray peak_array, bool (*predicate)(Peak));

int average_height(PeakArray peak_array);

void print_formatted(Peak peak);

string format_kind(MountainType kind);

void print_peaks(PeakArray peak_array, void (*formatter)(Peak) );

bool et_peaks(Peak cmp);

PeakArray init_peaks() {
	return {new Peak[] {
		{"Everest","Nepal",MountainType::FOLD,8848},
		{"Elbrus","Russia",MountainType::SHIELD_VOLCANO,5642},
		{"Fuji","Japan",MountainType::STRATOVOLCANO,3776},
		{"Etna","Italy",MountainType::STRATOVOLCANO,3357},
		{"Mont Blanc","France",MountainType::FOLD, 4808},
		{"K2","Pakistan",MountainType::FOLD,8611},
		{"Kangchenjunga","India",MountainType::FOLD,8586},
		{"Klyuchevskaya","Russia",MountainType::STRATOVOLCANO,4750},
		{"Lhotse","Nepal",MountainType::FOLD,8516},
		{"Aconcagua","Argentina",MountainType::FOLD,6961},
		{"Denali","USA",MountainType::TEUTONIC_UPLIFT,6190},
		{"Kilimanjaro","Tanzania",MountainType::STRATOVOLCANO,5895},
		{"Table Mountain","South Africa",MountainType::PLATEU,1086},
		{"Makalu","Nepal",MountainType::FOLD,8485},
		{"Cho Oyu","Nepal",MountainType::FOLD,8188},
		{"Dhaulagiri","Nepal",MountainType::FOLD,8167},
		{"Manaslu","Nepal",MountainType::FOLD,8163},
		{"Nanga Parbat","Pakistan",MountainType::FOLD,8126},
		{"Annapurna","Nepal",MountainType::FOLD,8091},
		{"Kosciuszko","Australia",MountainType::PLATEU,2228},
	},20};
}

void print_peaks(PeakArray peak_array, void (*formatter)(Peak) ) {
	for(int i = 0; i < peak_array.size; i++){
		formatter(peak_array.peaks[i]);
	}
}

string format_kind(MountainType kind) {
	switch(kind) {
        case FOLD:
			return "Fold";
        case TEUTONIC_UPLIFT:
			return "Teutonic_uplift";
        case STRATOVOLCANO:
			return "Stratovolcano";
        case PLATEU:
			return "Plateu";
        case SHIELD_VOLCANO:
          	return "Shield volcano";
	}
	return "Cool";
}

void print_formatted(Peak peak) {
	cout << peak.name << "\nCountry: " << peak.country << "\nKind of a mountain: " << format_kind(peak.kind) << "\nHeight: " << peak.height << endl << endl;
}

void print_countries(Peak peak) {
	cout << peak.name << "\nCountry: " << peak.country << endl << endl;
}

int average_height(PeakArray peak_array) {
	int result = 0;
	for(int i = 0; i < peak_array.size; i++) {
		result += peak_array.peaks[i].height;
	}
	return result / peak_array.size;
}

PeakArray filter_peaks(PeakArray peak_array, bool (*predicate)(Peak), int max_size = -1) {
	PeakArray new_array = {new Peak[peak_array.size],0};
	
	for(int i = 0; i < peak_array.size; i++) {
		if (predicate(peak_array.peaks[i])){
			new_array.peaks[new_array.size] = peak_array.peaks[i];
			new_array.size++;
			if (--max_size == 0){
				break;
			}
		}
	}

	return new_array;
}

PeakArray filter_by_country(PeakArray peak_array, char country[20]) {
	PeakArray new_array = {new Peak[peak_array.size],0};
	
	for(int i = 0; i < peak_array.size; i++) {
		if (strcmp(peak_array.peaks[i].country,country)){
			new_array.peaks[new_array.size] = peak_array.peaks[i];
			new_array.size++;
		}
	}

	return new_array;
}

// Сортируем пики по предикату. Предикат должен вернуть true если надо поменять левый и правый операнды
void sort_peaks(PeakArray peak_array, bool (*predicate)(Peak,Peak)) {
	bool continue_sort = true;
	while (continue_sort) {
		continue_sort = false;
		for (int i = 0; i < peak_array.size - 1; i++) {
			if (predicate(peak_array.peaks[i],peak_array.peaks[i+1])) {
				swap_peaks(&peak_array.peaks[i], &peak_array.peaks[i+1]);
				continue_sort = true;
			}
		}
	}
}

void swap_peaks(Peak* peak_a, Peak* peak_b) {
	Peak intermediate = *peak_a;
	*peak_a = *peak_b;
	*peak_b = intermediate;
}

bool cmp_height(Peak first, Peak second) {
	return first.height > second.height;
}

bool et_peaks(Peak cmp) {
	return cmp.height >= 8000;
}

void transform_by_height(PeakArray peaks, int old_height, int new_height) {
	for (int i = 0; i < peaks.size; i++) {
		if (peaks.peaks[i].height == old_height) {
			peaks.peaks[i].height = new_height;
		}
	}
}

void replace_heights(PeakArray peak_array,char file[20]) {
	ifstream in;
	in.open(file);
	if (in.is_open()) {
		while (!in.eof()) {
			int old_height, new_height;
			in >> old_height >> new_height;
			transform_by_height(peak_array,old_height,new_height);
		}
	}
	else {
		cout << "File " << file << " does not exist!" << endl;
	}
	in.close();
}

void save_peak(Peak peak,char file[20]) {
	ofstream out(file,ios::binary | ios::out);
	if (out.is_open()) {
		out.write((char*)&peak, sizeof(peak));
		out.close();
	}
	else {
		cout << "Couldn't write into file: " << file << endl;
	}
	
}

Peak load_peak(char file[20]) {
	Peak result;
	
	ifstream in(file,ios::binary | ios::in);

	if (in.is_open()) {
		in.read((char*)&result, sizeof(result));
		in.close();
	}
	else {
		cout << "File " << file << " most likely does not exist!" << endl;
	}


	return result;
}

int main() {
	setlocale(LC_ALL,"");
	PeakArray peaks = init_peaks();
	//print_peaks(peaks, print_formatted);
	
	cout << "Среднее значение высот вершин:\n" << average_height(peaks) << endl;
	cout << "\nОтсортированные вершины:" << endl;

	sort_peaks(peaks, cmp_height);
	print_peaks(peaks, print_formatted);

	cout << "\nТри вершины с высотой более 8000:" << endl;

	PeakArray filtered = filter_peaks(peaks, et_peaks,3);
	print_peaks(filtered,print_countries);
	
	cout << "Введите страну..." << endl;
	char country[20];
	cin >> country;
	// Оно как бы делает утечку памяти, но по заданию функция должна быть обёрточной.
	print_peaks(filter_by_country(peaks, country), print_formatted);

	replace_heights(peaks, "replace.txt");
	sort_peaks(peaks, cmp_height);
	cout << "Заменённые значение вершин:" << endl;
	print_peaks(peaks, print_formatted);

	save_peak(peaks.peaks[11], "eleventh_peak.some");
	cout << "Сохранённая вершина:" << endl;
	print_formatted(load_peak("eleventh_peak.some"));

	delete [] peaks.peaks;
	delete [] filtered.peaks;
	return 0;
}
