static int calcularGananciaTotalPorVehiculo(int[,] entregas, int[] pesosDias, int indiceVehiculo)
{
    int columnas = entregas.GetLength(1);
    int gananciaTotal = 0;

    for (int dia = 0; dia < columnas; dia++)
    {
        gananciaTotal += entregas[indiceVehiculo, dia] * pesosDias[dia];
    }

    return gananciaTotal;
}
