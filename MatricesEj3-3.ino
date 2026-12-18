static int diaDeMayorRendimientoFlota(int[,] entregas, int[] pesosDias)
{
    int filas = entregas.GetLength(0);
    int columnas = entregas.GetLength(1);

    int mejorDia = 0;
    int mayorRendimiento = int.MinValue;

    for (int dia = 0; dia < columnas; dia++)
    {
        int entregasDia = 0;
        for (int vehiculo = 0; vehiculo < filas; vehiculo++)
        {
            entregasDia += entregas[vehiculo, dia];
        }

        int rendimientoDia = entregasDia * pesosDias[dia];
        if (rendimientoDia > mayorRendimiento)
        {
            mayorRendimiento = rendimientoDia;
            mejorDia = dia;
        }
    }

    return mejorDia;
}
