#include "gauss.h"
#include <stddef.h>
/**
- Zwraca 0 - eliminacja zakonczona sukcesem
- Zwraca 1 - macierz osobliwa - dzielenie przez 0
 */
int eliminate(Matrix* mat, Matrix* b) {
	if (mat == NULL || b == NULL || mat->r != mat->c || b->r != mat->r || b->c != 1 || b->r <= 0 || mat->r <= 0 || mat->c <= 0)
		return 1;

	for (int j = 0; j < mat->r - 1; j++) {
		// Szukanie wiersza z największym elementem co do modułu w kolumnie j
		int max_row = j;
		double max_val = mat->data[j][j] < 0 ? -mat->data[j][j] : mat->data[j][j];

		for (int w = j + 1; w < mat->r; w++) {
			double val = mat->data[w][j] < 0 ? -mat->data[w][j] : mat->data[w][j];
			if (val > max_val) {
				max_val = val;
				max_row = w;
			}
		}

		// Zamiana wiersza j z max_row w obu macierzach
		if (max_row != j) {
			double* tmp_row = mat->data[j];
			mat->data[j] = mat->data[max_row];
			mat->data[max_row] = tmp_row;

			double tmp_b = b->data[j][0];
			b->data[j][0] = b->data[max_row][0];
			b->data[max_row][0] = tmp_b;
		}

		if (mat->data[j][j] == 0)
			return 1;

		// Zerowanie elementów poniżej przekątnej w kolumnie j
		for (int i = j + 1; i < mat->r; i++) {
			double mnoznik = mat->data[i][j] / mat->data[j][j];
			for (int k = j; k < mat->c; k++) {
				mat->data[i][k] = mat->data[i][k] - mat->data[j][k] * mnoznik;
			}
			b->data[i][0] = b->data[i][0] - b->data[j][0] * mnoznik;
		}
	}

	if (mat->data[mat->r - 1][mat->c - 1] == 0)
		return 1;

	return 0;
}