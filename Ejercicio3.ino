static int[] ordenar(int[] arreglo)
{
    if (arreglo == null || arreglo.Length <= 1)
    {
        return arreglo;
    }

    int n = arreglo.Length;
    for (int i = 0; i < n - 1; i++)
    {
        bool intercambio = false;
        for (int j = 0; j < n - 1 - i; j++)
        {
            if (arreglo[j] > arreglo[j + 1])
            {
                int temp = arreglo[j];
                arreglo[j] = arreglo[j + 1];
                arreglo[j + 1] = temp;
                intercambio = true;
            }
        }

        if (!intercambio)
        {
            break;
        }
    }

    return arreglo;
}
