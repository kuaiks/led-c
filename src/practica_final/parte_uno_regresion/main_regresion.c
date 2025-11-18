#include <stdio.h>
#include "regresion.h"

int main() {
    double coef[] = {2.0, 0.5, -1.0}; // β0 = 2.0, β1 = 0.5, β2 = -1.0
    double x[] = {4.0, 1.0}; // x1 = 4.0, x2 = 1.0
    double y_pred = predict(coef, x, 2);
    
    printf("Prediccion de la Regresion Lineal\n");
    printf("Coeficientes: β0=%.2f, β1=%.2f, β2=%.2f\n", coef[0], coef[1], coef[2]);
    printf("Variables: x1=%.2f, x2=%.2f\n", x[0], x[1]);
    printf("Prediccion: %.2f\n", y_pred);
    printf("Calculo: %.2f + %.2f*%.2f + %.2f*%.2f = %.2f\n\n", 
           coef[0], coef[1], x[0], coef[2], x[1], y_pred);
    
    // El ejemplo adicional
    double coef2[] = {1.0, 2.0, -0.5, 1.5};
    double x2[] = {3.0, 2.0, 1.0};
    double y_pred2 = predict(coef2, x2, 3);
    
    printf("Ejemplo Adicional\n");
    printf("Coeficientes: β0=%.2f, β1=%.2f, β2=%.2f, β3=%.2f\n", 
           coef2[0], coef2[1], coef2[2], coef2[3]);
    printf("Variables: x1=%.2f, x2=%.2f, x3=%.2f\n", x2[0], x2[1], x2[2]);
    printf("Prediccion: %.2f\n", y_pred2);
    
    return 0;
}