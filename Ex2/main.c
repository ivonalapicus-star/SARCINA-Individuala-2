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
        int b = v[i];
        v[i] = v[a];
        v[a] = b;
    }
}


void swap(int *a, int *b) {
    int x = *a;
    *a = *b;
    *b = x;
}

int partition(int *v, int low, int high) {
    int p = v[high];
    int i = low - 1;

    for(int j = low; j < high; j++) {
        if(v[j] <= p) {
            i++;
            swap(&v[i], &v[j]);
        }
    }
    swap(&v[i+1], &v[high]);
    return i+1;
}

void quickSort(int *v, int low, int high) {
    if(low < high) {
        int pi = partition(v, low, high);
        quickSort(v, low, pi - 1);
        quickSort(v, pi + 1, high);
    }
}

int linearSearch(int v[], int n, int x) {
    for (int i = 0; i < n; i++) {
        if (v[i] == x) {
            return i;
        }
    }
    return -1;
}

int binarySearch(int v[], int n, int x) {
    int st = 0, dr = n - 1;

    while (st <= dr) {
        int mid = (st + dr) / 2;

        if (v[mid] == x)
            return mid;
        else if (v[mid] < x)
            st = mid + 1;
        else
            dr = mid - 1;
    }

    return -1;
}
void meniu() {
    printf("\n\tMENIU\n");
    printf("1. Initializare tablou cu numere aleatorii\n");
    printf("2. Afisarea tabloului\n");
    printf("3. Eliberarea memoriei tabloului\n");
    printf("4. Cautarea unui numar din tablou utilizand metoda de cautare linear search\n");
    printf("5. Cautarea unui numar din tablou utilizand metoda de cautare binary search\n");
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
            case 4: {
                if (v == NULL || n <= 0) {
                    printf("Vector invalid!\n");
                    break;
                }
                int x;
                printf("Introdu numarul cautat: ");
                scanf("%d", &x);
                clock_t start = clock();
                int poz = linearSearch(v, n, x);
                clock_t end = clock();
                double timp = (double)(end - start) / CLOCKS_PER_SEC;

                if (poz != -1)
                    printf("Gasit la pozitia %d\n", poz);
                else
                    printf("Nu a fost gasit\n");

                printf("Timp executie: %f secunde\n", timp);
                break;
            }
            case 5: {
                if (v == NULL || n <= 0) {
                    printf("Vector invalid!\n");
                    break;
                }
                int x;
                printf("Introdu numarul cautat: ");
                scanf("%d", &x);

        int *vCopy = malloc(n * sizeof(int));
        if(!vCopy) {
            printf("Eroare alocare memorie!\n");
            break;
        }
        memcpy(vCopy, v, n * sizeof(int));
        quickSort(vCopy, 0, n-1);

        printf("Vector sortat QuickSort: ");
        afisareTab(vCopy, n);

                clock_t start = clock();
                int poz = binarySearch(vCopy, n, x);
                clock_t end = clock();
                double timp = (double)(end - start) / CLOCKS_PER_SEC;

                if (poz != -1)
        printf("Gasit la pozitia %d\n", poz);
                else
        printf("Nu a fost gasit\n");

                printf("Timp executie: %f secunde\n", timp);
                free(vCopy);
                break;
            }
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
