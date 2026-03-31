#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

void creareTab(int **v, int *n) {
    printf("n= ");
    scanf("%d", n);
    *v = (int*)malloc((*n) * sizeof(int));
    if(*v == NULL) {
        printf("Eroare alocare memorie!\n");
        exit(1);
    }
    for(int i = 0; i < *n; i++) {
        (*v)[i] = rand() % 1000;
    }
}

void afisareTab(int *v, int n) {
    for(int i = 0; i < n; i++) {
        printf("%d ", v[i]);
    }
    printf("\n");
}

void selectionSort(int *v, int n) {
    for(int i = 0; i < n-1; i++) {
        int a = i;
        for(int j = i+1; j < n; j++) {
            if(v[j] < v[a]) a = j;
        }
        int temp = v[i];
        v[i] = v[a];
        v[a] = temp;
    }
}


void swap(int *a, int *b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}

int partition(int *arr, int low, int high) {
    int pivot = arr[high];
    int i = low - 1;

    for(int j = low; j < high; j++) {
        if(arr[j] <= pivot) {
            i++;
            swap(&arr[i], &arr[j]);
        }
    }
    swap(&arr[i+1], &arr[high]);
    return i+1;
}

void quickSort(int *arr, int low, int high) {
    if(low < high) {
        int pi = partition(arr, low, high);
        quickSort(arr, low, pi - 1);
        quickSort(arr, pi + 1, high);
    }
}


void meniu() {
    printf("\n\tMENIU\n");
    printf("1. Initializare tablou cu numere aleatorii\n");
    printf("2. Afisarea tabloului\n");
    printf("3. Eliberarea memoriei tabloului\n");
    printf("4. Sortarea tabloului cu Selection Sort\n");
    printf("5. Sortarea tabloului cu QuickSort\n");
    printf("0. Iesire din MENIU\n");
    printf("Alegeti optiunea: ");
}

int main() {
    int *v = NULL, n, optiunea;
    srand(time(NULL));

    do {
        meniu();
        scanf("%d", &optiunea);

        switch(optiunea) {
            case 1:
                if(v) free(v);
                creareTab(&v, &n);
                break;
            case 2:
                if(v) afisareTab(v, n);
                else printf("Vectorul nu este initializat!\n");
                break;
            case 3:
                if(v) {
                    free(v);
                    v = NULL;
                    printf("Memorie eliberata\n");
                } else {
                    printf("Vectorul nu este initializat!\n");
                }
                break;
            case 4:
    if(v) {
        int *vCopy = malloc(n * sizeof(int));
        if(!vCopy) {
            printf("Eroare alocare memorie!\n");
            break;
        }
        memcpy(vCopy, v, n * sizeof(int));

        clock_t start = clock();
        selectionSort(vCopy, n);
        clock_t end = clock();
        double t = (double)(end - start) / CLOCKS_PER_SEC;

        printf("Vector sortat Selection Sort: ");
        afisareTab(vCopy, n);
        printf("Timp Selection Sort: %lf secunde\n", t);

        free(vCopy);
    } else {
        printf("Vectorul nu este initializat!\n");
    }
    break;

case 5:
    if(v) {
        int *vCopy = malloc(n * sizeof(int));
        if(!vCopy) {
            printf("Eroare alocare memorie!\n");
            break;
        }
        memcpy(vCopy, v, n * sizeof(int));

        clock_t start = clock();
        quickSort(vCopy, 0, n-1);
        clock_t end = clock();
        double t = (double)(end - start) / CLOCKS_PER_SEC;

        printf("Vector sortat QuickSort: ");
        afisareTab(vCopy, n);
        printf("Timp QuickSort: %lf secunde\n", t);

        free(vCopy);
    } else {
        printf("Vectorul nu este initializat!\n");
    }
    break;
            case 0:
                if(v)
                    free(v);
                printf("Program terminat. Memoria a fost eliberata.\n");
                break;
            default:
                printf("Optiune invalida!\n");
        }
    } while(optiunea != 0);

    return 0;
}
