// ADS Praktikum 2.1 Sortieren
// Name: Mohamed Houmani
#include "sorting.h"
#include <cmath>
#include <algorithm>

namespace sorting {

	//****************
	// InsertionSort *
	//****************
	void InsertionSort(vector<int>& arr, int n)
	{
		for (int i = 1; i < n; i++) {
			int temp = arr[i];
			int j = i - 1;
			while (j >= 0 && arr[j] > temp) {
				arr[j + 1] = arr[j];
				j--;
			}
			arr[j + 1] = temp;
		}
	}

	//************
	// QuickSort *
	//************
	void QuickSort(vector<int>& arr, int left, int right)
	{
		if (left < right) {
			int pivot = arr[right];
			int  i = left - 1 ;
			for (int j = left; j < right; j++) {
				if (arr[j] <= pivot) {
					i++;
					std::swap(arr[i], arr[j]);
				}
			}
			std::swap(arr[i + 1], arr[right] );
			int pi = i + 1;
			QuickSort (arr, left, pi - 1);
			QuickSort (arr, pi + 1, right);
		}
	}

	//************
	// MergeSort *
	//************
	void Merge(vector<int>& a, vector<int>& b, int low, int pivot, int high)
	{
		int i = low, j = pivot + 1, k = low;
		while (i <= pivot && j <= high) {
			if (a[i] <= a[j])
				b[k++] = a[i++];
			else
				b[k++] = a[j++];
		}
		while (i <= pivot) b[k++] = a[i++];
		while (j <= high) b[k++] = a[j++];
		for (int l = low; l <= high; l++)
			a[l] = b[l];
	}

	void MergeSort(vector<int>& a, vector<int>& b, int low, int high)
	{      
		if (low < high) {
			int pivot = (low + high) / 2;
			MergeSort(a, b, low, pivot);
			MergeSort(a, b, pivot + 1, high);
			Merge(a, b, low, pivot, high);
		}
	}

	//************
	// HeapSort  *
	//************
	void heapify(vector<int>& arr, int n, int i)
	{
		int maximum = i;
		int l = 2 * i + 1;
		int r = 2 * i + 2;

		if ( l < n && arr[l] > arr[maximum] ) maximum = l;
		if ( r < n && arr[r] > arr[maximum] ) maximum = r;

		if ( maximum != i ) {
			std::swap(arr[i], arr[maximum]);
			heapify(arr, n, maximum);
		}
	}

	void HeapSort(vector<int>& a, int n)
	{
		int i = n / 2 - 1;
		while ( i >= 0 ) {
			heapify(a, n, i);
			i--;
		}

		i = n - 1;
		while ( i > 0 ) {
			std::swap(a[0], a[i]);
			heapify(a, i, 0);
			i--;
		}
	}

	//************
	// Shellsort *
	//************
	void ShellSort_2n(vector<int>& a, int n)
	{
		vector<int> gaps;
		for (int h = 1; (1 << h) - 1 < n; h++)
			gaps.push_back((1 << h) - 1);

		reverse(gaps.begin(), gaps.end());

		for (int gap : gaps) {
			for (int i = gap; i < n; i++) {
				int temp = a[i];
				int j;
				for (j = i; j >= gap && a[j - gap] > temp; j -= gap)
					a[j] = a[j - gap];
				a[j] = temp;
			}
		}
	}

	void ShellSort_2Square(vector<int>& a, int n)
	{
		vector<int> gaps;
		for (int i = 1; i < n; i *= 2)
			gaps.push_back(i);

		reverse(gaps.begin(), gaps.end());

		for (int gap : gaps) {
			for (int i = gap; i < n; ++i) {
				int wertaktuell = a[i];
				int j;
				for (j = i; j >= gap && a[j - gap] > wertaktuell; j -= gap)
					a[j] = a[j - gap];
				a[j] = wertaktuell;
			}
		}
	}

	//***************
	// CountingSort *
	//***************
	void CountingSort(vector<int>& a, int left, int right)
	{
		int maxValue = *max_element(a.begin() + left, a.begin() + right + 1);
		int minValue = *min_element(a.begin() + left, a.begin() + right + 1);
		int range = maxValue - minValue + 1;

		vector<int> count(range, 0);
		vector<int> output(right - left + 1);

		for (int i = left; i <= right; i++)
			count[a[i] - minValue]++;

		for (int i = 1; i < range; i++)
			count[i] += count[i - 1];

		for (int i = right; i >= left; i--)
			output[count[a[i] - minValue]--] = a[i];

		for (int i = 0; i < output.size(); i++)
			a[left + i ] = output[i];
	}

	//************
	// RadixSort *
	//************
	void RadixSort(vector<int>& arr, int left, int right)
	{  
		// Hier bestimmen wir den grössten wert um zu wissen wie viel ziffern zu sortieren sind
		int maxValue = *max_element(arr.begin() + left, arr.begin() + right + 1);
		 // Schleife durchläuft alle Ziffern 
		for (int exponent = 1; maxValue / exponent > 0; exponent *= 10) {
			vector<int> sortedArray(right - left + 1);
			int count[10] = { 0 };

			// Digits zählen 
			for (int i = left; i <= right; i++) {
				int digit = (arr[i] / exponent) % 10;
				++count[digit];
			}
			// kumulierte hauefigkeit der Ziffern
			for (int i = 1; i < 10; i++) {
				count[ i] += count[i - 1];
			}

			for (int i = right; i >= left;i--) {
				int digit = (arr[i] / exponent) % 10;
				sortedArray[--count[digit]] = arr[i];
			}

			for (int i = 0; i < sortedArray.size(); i++ ) {
				arr[ left + i] = sortedArray[i];
			}
		}
	}


	//*******************
	// Helper Functions *
	//*******************
	void randomizeVector(vector<int>& array, int n) {
		array.resize(n);
		for ( int i = 0; i < n ; i++)
			array[i] = rand() % 1000000;
	}

}
