#include <stdio.h>
#include <stdlib.h>
#include "matrix.h"

int main() {
    Matrix m1, m2, result, bad_result;
    MatrixStatus status;

    printf("=== SETUP: Creazione Matrici ===\n");
    // M1: 3 colonne, 2 righe (2x3 in termini matematici)
    matrix_create(&m1, 3, 2); 
    
    // M2: 2 colonne, 3 righe (3x2 in termini matematici)
    matrix_create(&m2, 2, 3); 
    
    // Risultato atteso: 2 colonne, 2 righe (2x2)
    matrix_create(&result, 2, 2); 

    // Popoliamo M1 con:
    // [ 1.0  2.0  3.0 ]
    // [ 4.0  5.0  6.0 ]
    matrix_set(&m1, 0, 0, 1.0); matrix_set(&m1, 1, 0, 2.0); matrix_set(&m1, 2, 0, 3.0);
    matrix_set(&m1, 0, 1, 4.0); matrix_set(&m1, 1, 1, 5.0); matrix_set(&m1, 2, 1, 6.0);

    // Popoliamo M2 con:
    // [  7.0   8.0 ]
    // [  9.0  10.0 ]
    // [ 11.0  12.0 ]
    matrix_set(&m2, 0, 0, 7.0);  matrix_set(&m2, 1, 0, 8.0);
    matrix_set(&m2, 0, 1, 9.0);  matrix_set(&m2, 1, 1, 10.0);
    matrix_set(&m2, 0, 2, 11.0); matrix_set(&m2, 1, 2, 12.0);

    printf("\nMatrice M1 (2x3):\n");
    matrix_print(&m1);

    printf("\nMatrice M2 (3x2):\n");
    matrix_print(&m2);

    printf("\n=== TEST 1: Prodotto Riga per Colonna Valido ===\n");
    status = matrix_product(&m1, &m2, &result);
    
    if (status == MATRIX_SUCCESS) {
        printf("Prodotto calcolato con successo! Risultato (2x2):\n");
        matrix_print(&result);
        /* * RISULTATO ATTESO:
         * [ 58.00  64.00 ]
         * [ 139.00 154.00]
         */
    } else {
        printf("Errore nel calcolo del prodotto (Codice: %d)\n", status);
    }

    printf("\n=== TEST 2: Controllo Sicurezza Dimensioni ===\n");
    // Proviamo a passare una matrice risultato con dimensioni sbagliate (es. 3x3)
    matrix_create(&bad_result, 3, 3);
    printf("Tento di salvare il risultato in una matrice 3x3...\n");
    
    status = matrix_product(&m1, &m2, &bad_result);
    if (status == MATRIX_ERR_DIM) {
        printf("SUCCESSO DIFENSIVO: La libreria ha bloccato l'operazione (Errore Dimensioni)!\n");
    } else {
        printf("ATTENZIONE: La libreria non ha rilevato l'errore dimensionale!\n");
    }

    // Pulizia finale
    matrix_free(&m1);
    matrix_free(&m2);
    matrix_free(&result);
    matrix_free(&bad_result);
    
    printf("\nMemoria liberata. Test completato!\n");

    return 0;
}