#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define ZONAS 5
#define DIAS 30
#define LIMITE 50

struct Zona
{
    char nombre[30];
    float co2;
    float so2;
    float no2;
    float pm25;
    float temperatura;
    float humedad;
    float viento;
    float historial[DIAS];
    float promedio;
    float prediccion;
};

struct Zona zonas[ZONAS];

void ingresarDatos(struct Zona *z);
void mostrarDatos(struct Zona *z);
void calcularPromedio(struct Zona *z);
void calcularPrediccion(struct Zona *z);
void mostrarAlertas(struct Zona *z);
void recomendaciones(struct Zona *z);
void guardarReporte(struct Zona *z);

int main()
{
    int opcion;

    do
    {
        printf("\n====================================");
        printf("\n SISTEMA DE CONTAMINACION DEL AIRE");
        printf("\n====================================");
        printf("\n1. Ingresar datos");
        printf("\n2. Mostrar datos");
        printf("\n3. Calcular promedio historico");
        printf("\n4. Predecir contaminacion");
        printf("\n5. Mostrar alertas");
        printf("\n6. Recomendaciones");
        printf("\n7. Guardar reporte");
        printf("\n8. Salir");
        printf("\n\nSeleccione una opcion: ");
        scanf("%d", &opcion);

        switch (opcion)
        {
        case 1:
            ingresarDatos(zonas);
            break;
        case 2:
            mostrarDatos(zonas);
            break;
        case 3:
            calcularPromedio(zonas);
            break;
        case 4:
            calcularPrediccion(zonas);
            break;
        case 5:
            mostrarAlertas(zonas);
            break;
        case 6:
            recomendaciones(zonas);
            break;
        case 7:
            guardarReporte(zonas);
            break;
        case 8:
            printf("\nPrograma finalizado.\n");
            break;
        default:
            printf("\nOpcion incorrecta.\n");
        }
    } while (opcion != 8);

    return 0;
}

void ingresarDatos(struct Zona *z)
{
    int i, j;
    printf("\n===== INGRESO DE DATOS =====\n");
    for (i = 0; i < ZONAS; i++)
    {
        printf("\nZona %d\n", i + 1);
        printf("Nombre: ");
        scanf("%s", z[i].nombre);
        printf("CO2: ");
        scanf("%f", &z[i].co2);
        printf("SO2: ");
        scanf("%f", &z[i].so2);
        printf("NO2: ");
        scanf("%f", &z[i].no2);
        printf("PM2.5: ");
        scanf("%f", &z[i].pm25);
        printf("Temperatura: ");
        scanf("%f", &z[i].temperatura);
        printf("Humedad: ");
        scanf("%f", &z[i].humedad);
        printf("Velocidad del viento: ");
        scanf("%f", &z[i].viento);
        printf("\nIngrese los datos historicos de los ultimos 30 dias\n");
        for (j = 0; j < DIAS; j++)
        {
            printf("Dia %d: ", j + 1);
            scanf("%f", &z[i].historial[j]);
        }
        z[i].promedio = 0;
        z[i].prediccion = 0;
    }
    printf("\nDatos registrados correctamente.\n");
}

void mostrarDatos(struct Zona *z)
{
    int i;
    printf("\n=========== DATOS REGISTRADOS ===========\n");
    for (i = 0; i < ZONAS; i++)
    {
        printf("\nZona %d", i + 1);
        printf("\nNombre: %s", z[i].nombre);
        printf("\nCO2: %.2f", z[i].co2);
        printf("\nSO2: %.2f", z[i].so2);
        printf("\nNO2: %.2f", z[i].no2);
        printf("\nPM2.5: %.2f", z[i].pm25);
        printf("\nTemperatura: %.2f", z[i].temperatura);
        printf("\nHumedad: %.2f", z[i].humedad);
        printf("\nViento: %.2f", z[i].viento);
        printf("\nPromedio: %.2f", z[i].promedio);
        printf("\nPrediccion: %.2f", z[i].prediccion);
        printf("\n------------------------------------\n");
    }
}

void calcularPromedio(struct Zona *z)
{
    int i, j;
    float suma;
    printf("\n===== PROMEDIOS HISTORICOS =====\n");
    for (i = 0; i < ZONAS; i++)
    {
        suma = 0;
        for (j = 0; j < DIAS; j++)
        {
            suma += z[i].historial[j];
        }
        z[i].promedio = suma / DIAS;
        printf("%s -> Promedio: %.2f", z[i].nombre, z[i].promedio);
        if (z[i].promedio > LIMITE)
        {
            printf(" (Supera el limite)");
        }
        printf("\n");
    }
}

void calcularPrediccion(struct Zona *z)
{
    int i;
    printf("\n===== PREDICCION PARA 24 HORAS =====\n");
    for (i = 0; i < ZONAS; i++)
    {
        z[i].prediccion = (z[i].historial[29] * 0.50) + (z[i].historial[28] * 0.30) + (z[i].historial[27] * 0.20);
        if (z[i].viento < 10)
        {
            z[i].prediccion += 5;
        }
        if (z[i].temperatura > 30)
        {
            z[i].prediccion += 3;
        }
        if (z[i].humedad > 80)
        {
            z[i].prediccion += 2;
        }
        printf("%s -> Prediccion: %.2f\n", z[i].nombre, z[i].prediccion);
    }
}

void mostrarAlertas(struct Zona *z)
{
    int i;
    int alerta = 0;
    printf("\n===== ALERTAS =====\n");
    for (i = 0; i < ZONAS; i++)
    {
        if (z[i].prediccion > LIMITE)
        {
            printf("ALERTA en %s: nivel de contaminacion alto (%.2f)\n", z[i].nombre, z[i].prediccion);
            alerta = 1;
        }
    }
    if (alerta == 0)
    {
        printf("No hay alertas en ninguna zona.\n");
    }
}

void recomendaciones(struct Zona *z)
{
    int i;
    printf("\n===== RECOMENDACIONES =====\n");
    for (i = 0; i < ZONAS; i++)
    {
        printf("\nZona: %s\n", z[i].nombre);
        if (z[i].prediccion > LIMITE)
        {
            printf("- Reducir trafico vehicular\n");
            printf("- Suspender actividades al aire libre\n");
            printf("- Controlar emisiones industriales\n");
        }
        else if (z[i].prediccion > LIMITE * 0.7)
        {
            printf("- Usar transporte publico\n");
            printf("- Evitar quema de basura\n");
        }
        else
        {
            printf("- Calidad del aire aceptable\n");
        }
    }
}

void guardarReporte(struct Zona *z)
{
    FILE *archivo;
    int i;
    archivo = fopen("reporte.txt", "w");
    if (archivo == NULL)
    {
        printf("\nError al crear el archivo.\n");
        return;
    }
    fprintf(archivo, "REPORTE DE CONTAMINACION DEL AIRE\n");
    fprintf(archivo, "==================================\n\n");
    for (i = 0; i < ZONAS; i++)
    {
        fprintf(archivo, "Zona: %s\n", z[i].nombre);
        fprintf(archivo, "CO2: %.2f\n", z[i].co2);
        fprintf(archivo, "SO2: %.2f\n", z[i].so2);
        fprintf(archivo, "NO2: %.2f\n", z[i].no2);
        fprintf(archivo, "PM2.5: %.2f\n", z[i].pm25);
        fprintf(archivo, "Promedio historico: %.2f\n", z[i].promedio);
        fprintf(archivo, "Prediccion: %.2f\n", z[i].prediccion);
        if (z[i].prediccion > LIMITE)
        {
            fprintf(archivo, "ESTADO: ALERTA\n");
        }
        else
        {
            fprintf(archivo, "ESTADO: NORMAL\n");
        }
        fprintf(archivo, "--------------------------\n");
    }
    fclose(archivo);
    printf("\nReporte guardado correctamente en 'reporte.txt'\n");
}