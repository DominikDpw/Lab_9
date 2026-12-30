#include "gauss.h"
#include <stddef.h>
/**
 * Zwraca 0 - elimnacja zakonczona sukcesem
 * Zwraca 1 - macierz osobliwa - dzielenie przez 0
 */
int eliminate(Matrix* mat, Matrix* b) {
	if (mat == NULL || b == NULL || mat->r != mat->c || b->r != mat->r || b->c != 1 || b->r <= 0 || mat->r <= 0 || mat->c <= 0)
		return 1;
	for (int i = 1; i < mat->r; i++) {
		// Wybór elementu głównego
int ind = i - 1;
int sign_a = mat->data[ind][i - 1] < 0 ? -1 : 1;

for (int j = i; j < mat->r; j++) {
    int sign_b = mat->data[j][i - 1] < 0 ? -1 : 1;

    if (mat->data[ind][i - 1] * sign_a <
        mat->data[j][i - 1] * sign_b) {
        ind = j;
        sign_a = sign_b;
    }
}

if (ind != i - 1) {
    double* tmp = mat->data[ind];
    mat->data[ind] = mat->data[i - 1];
    mat->data[i - 1] = tmp;

    double tmp_b = b->data[ind][0];
    b->data[ind][0] = b->data[i - 1][0];
    b->data[i - 1][0] = tmp_b;
}

		for (int j = 0; j < i; j++) {
			if (mat->data[j][j] == 0)
				return 1;
			double mnoznik = mat->data[i][j] / mat->data[j][j];
			for (int k = 0; k < mat->c; k++) {
				mat->data[i][k] = mat->data[i][k] - mat->data[j][k] * mnoznik;
			}
			b->data[i][0] = b->data[i][0] - b->data[j][0] * mnoznik;
		}
	}
	if (mat->data[mat->c - 1][mat->r - 1] == 0)
		return 1;
	return 0;
}
