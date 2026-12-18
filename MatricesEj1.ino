static int filaMaximoElemento(int[,] matriz)
{
    if (matriz == null || matriz.GetLength(0) == 0 || matriz.GetLength(1) == 0)
    {
        throw new ArgumentException("La matriz no puede estar vacía.");
    }

    int filas = matriz.GetLength(0);
    int columnas = matriz.GetLength(1);

    int maxValor = matriz[0, 0];
    int filaMax = 0;

    for (int i = 0; i < filas; i++)
    {
        for (int j = 0; j < columnas; j++)
        {
            if (matriz[i, j] > maxValor)
            {
                maxValor = matriz[i, j];
                filaMax = i;
            }
        }
    }

    return filaMax;
}
