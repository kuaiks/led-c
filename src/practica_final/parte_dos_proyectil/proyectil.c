#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif
 // Box muller distribution
double normal_random(double mean, double stddev) {
    double u1 = (rand() + 1.0) / (RAND_MAX + 2.0); // Evitar 0
    double u2 = (rand() + 1.0) / (RAND_MAX + 2.0);
    
    double z0 = sqrt(-2.0 * log(u1)) * cos(2.0 * M_PI * u2);
    return mean + stddev * z0;
}

double calculate_yf(double y0, double x, double vi, double theta) {
    double theta_rad = theta * M_PI / 180.0; // conversion a radianes
    double g = 9.81; //  aceleracion por fg
    
    // Componentes de velocidad inicial
    double vx = vi * cos(theta_rad);
    double vy = vi * sin(theta_rad);
    
    double t = x / vx;
    
    return y0 + vy * t - 0.5 * g * t * t;
}

void create_histogram(double data[], int n, int nbins, double min_val, double max_val, 
                      double *mean, double *stddev) {
    
    *mean = 0.0;
    for (int i = 0; i < n; i++) {
        *mean += data[i];
    }
    *mean /= n;
    
    *stddev = 0.0;
    for (int i = 0; i < n; i++) {
        *stddev += (data[i] - *mean) * (data[i] - *mean);
    }
    *stddev = sqrt(*stddev / n);
    
    double bin_width = (max_val - min_val) / nbins;
    int *histogram = (int*)calloc(nbins, sizeof(int));
    
    for (int i = 0; i < n; i++) {
        int bin = (int)((data[i] - min_val) / bin_width);
        if (bin >= 0 && bin < nbins) {
            histogram[bin]++;
        }
    }
    
    // Imprimir histograma
    printf("\nHistograma (N=%d, Bins=%d)\n", n, nbins);
    printf("Bin Min\t\tBin Max\t\tFrecuencia\n");
    printf("----------------------------------------\n");
    
    for (int i = 0; i < nbins; i++) {
        double bin_min = min_val + i * bin_width;
        double bin_max = bin_min + bin_width;
        printf("%.4f\t\t%.4f\t\t%d\n", bin_min, bin_max, histogram[i]);
    }
    
    printf("\nStats:\n");
    printf("Media (yf): %.6f\n", *mean);
    printf("Desviacion estandar: %.6f\n", *stddev);
    printf("Valor min: %.6f\n", min_val);
    printf("Valor max: %.6f\n", max_val);
    
    free(histogram);
}

int main(int argc, char *argv[]) {
    // DEFAULT
    double y0 = 1.5;    // Altura inicial (m)
    double x = 10.0;    // Distancia horizontal (m)
    double v0 = 15.0;   // Velocidad inicial promedio (m/s)
    double dv0 = 0.5;   // Desviación estándar velocidad (m/s)
    double theta = 45.0; // Angulo promedio (grados)
    double dtheta = 2.0; // Desviación estándar ángulo (grados)
    int N = 10000;      // Número de repeticiones
    int nbins = 10;     // Número de bines
    

    if (argc >= 9) {
        y0 = atof(argv[1]);
        x = atof(argv[2]);
        v0 = atof(argv[3]);
        dv0 = atof(argv[4]);
        theta = atof(argv[5]);
        dtheta = atof(argv[6]);
        N = atoi(argv[7]);
        nbins = atoi(argv[8]);
    }
    
    printf("Simulacion Tiro Parabolico\n");
    printf("Parametros de entrada:\n");
    printf("y0 = %.2f m, x = %.2f m\n", y0, x);
    printf("v0 = %.2f ± %.2f m/s\n", v0, dv0);
    printf("θ = %.2f ± %.2f grados\n", theta, dtheta);
    printf("Repeticiones: %d, Bins: %d\n", N, nbins);
    
    // Semilla para números aleatorios
    srand(42); 
    

    double *yf_results = (double*)malloc(N * sizeof(double));
    double yf_min = 1e9, yf_max = -1e9;
    

    for (int i = 0; i < N; i++) {
        // Generar valores aleatorios para vi y theta
        double vi = normal_random(v0, dv0);
        double thetai = normal_random(theta, dtheta);
        

        double yf = calculate_yf(y0, x, vi, thetai);
        yf_results[i] = yf;
        

        if (yf < yf_min) yf_min = yf;
        if (yf > yf_max) yf_max = yf;
    }
    

    double mean, stddev;
    create_histogram(yf_results, N, nbins, yf_min, yf_max, &mean, &stddev);
    
    free(yf_results);
    return 0;
}