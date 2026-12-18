static (int fila, int columna) buscarEnMatriz(int[,] matriz, int objetivo)
{
    if (matriz == null)
    {
        return (-1, -1);
    }

    int filas = matriz.GetLength(0);
    int columnas = matriz.GetLength(1);

    for (int i = 0; i < filas; i++)
    {
        for (int j = 0; j < columnas; j++)
        {
            if (matriz[i, j] == objetivo)
            {
                return (i, j);
            }
        }
    }

    return (-1, -1);
}
