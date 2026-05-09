#include <stdio.h>
#include <stdlib.h>

long pthFactor(long n, long p) {
    if(n < 1 || p < 1) return 0;
    
    long factors[1000];
    int count = 0;
    
    for(long i = 1; i*i <= n; i++) {
        if(n % i == 0) {
            factors[count++] = i;
            if(i != n/i && count < 1000)
                factors[count++] = n/i;
        }
    }
    
    for(int i = 0; i < count; i++) {
        for(int j = i+1; j < count; j++) {
            if(factors[i] > factors[j]) {
                long temp = factors[i];
                factors[i] = factors[j];
                factors[j] = temp;
            }
        }
    }
    
    if(p > count) return 0;
    return factors[p-1];
}

int main() {
    printf("%ld\n", pthFactor(10, 3));
    return 0;
}