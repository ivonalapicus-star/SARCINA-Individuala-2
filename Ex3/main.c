#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int *cif;
    int len;
} BigInt;

// estimare cifre
int estimare_cifre(int n) {
    if (n == 0) return 1;
    return (int)(n * 0.21) + 2;
}

// initializare
void init(BigInt *a, int val, int cap) {
    a->cif = (int*)malloc(cap * sizeof(int));
    a->len = 0;

    while (val > 0) {
        a->cif[a->len++] = val % 10;
        val /= 10;
    }

    if (a->len == 0) {
        a->cif[a->len++] = 0;
    }
}

// eliberare
void freeBigInt(BigInt *a) {
    free(a->cif);
}

// adunare: c = a + b
void add(BigInt *a, BigInt *b, BigInt *c) {
    int carry = 0;
    int max = (a->len > b->len) ? a->len : b->len;

    for (int i = 0; i < max || carry; i++) {
        int sum = carry;

        if (i < a->len) sum += a->cif[i];
        if (i < b->len) sum += b->cif[i];

        c->cif[i] = sum % 10;
        carry = sum / 10;
        c->len = i + 1;
    }
}

// copiere
void copy(BigInt *dest, BigInt *src) {
    dest->len = src->len;
    for (int i = 0; i < src->len; i++)
        dest->cif[i] = src->cif[i];
}

// afisare
void printBigInt(BigInt *a) {
    for (int i = a->len - 1; i >= 0; i--)
        printf("%d", a->cif[i]);
    printf("\n");
}

// fibonacci
void fibonacci(int n, BigInt *result) {
    int cap = estimare_cifre(n);

    BigInt a, b, temp;

    init(&a, 0, cap);
    init(&b, 1, cap);

    temp.cif = (int*)malloc(cap * sizeof(int));
    temp.len = 0;

    if (n == 0) {
        *result = a;
        freeBigInt(&b);
        free(temp.cif);
        return;
    }

    for (int i = 2; i <= n; i++) {
        add(&a, &b, &temp);

        copy(&a, &b);
        copy(&b, &temp);
    }

    // copiem rezultatul final
    result->cif = (int*)malloc(cap * sizeof(int));
    copy(result, &b);

    freeBigInt(&a);
    freeBigInt(&b);
    free(temp.cif);
}

int main() {
    int n;
    printf("Introdu N: ");
    scanf("%d", &n);

    BigInt result;

    clock_t start = clock();
    fibonacci(n, &result);
    clock_t end = clock();

    double timp = (double)(end - start) / CLOCKS_PER_SEC;

    printf("fib(%d) = ", n);

    if (n <= 1000)
        printBigInt(&result);
    else
        printf("[numar foarte mare]\n");

    printf("Timp: %.6f sec\n", timp);

    freeBigInt(&result);

    return 0;
}
