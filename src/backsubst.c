#include "backsubst.h"
/**
 * Zwraca 0 - wsteczne podstawienie zakonczone sukcesem
 * Zwraca 1 - błąd dzielenia przez 0 (element na diagonali = 0)
 * Zwraca 2 - błąd nieprawidłowych rozmiarów macierzy
 */
int  backsubst(Matrix *x, Matrix *mat, Matrix *b) 
{

	for (int i = x->r - 1; i >= 0; --i) 
	{
		double pom = 0;
		if(mat->data[i][i] == 0)
		{
			return 1;
		}

		for(int j = i + 1; j < x->r; ++j)
		{
			pom += mat->data[i][j] * x->data[j][0];
		}

		x->data[i][0] = (b->data[i][0]-pom) / mat->data[i][i];
	}
	return 0;
}


