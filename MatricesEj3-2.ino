static int obtenerVehiculoMasEficiente(int[,] entregas, int[] pesosDias)
{
    int filas = entregas.GetLength(0);
    int mejorVehiculo = 0;
    int mayorGanancia = calcularGananciaTotalPorVehiculo(entregas, pesosDias, 0);

    for (int vehiculo = 1; vehiculo < filas; vehiculo++)
    {
        int gananciaActual = calcularGananciaTotalPorVehiculo(entregas, pesosDias, vehiculo);
        if (gananciaActual > mayorGanancia)
        {
            mayorGanancia = gananciaActual;
            mejorVehiculo = vehiculo;
        }
    }

    return mejorVehiculo;
}
