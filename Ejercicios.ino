static int busquedaL(int[] arreglo, int objetivo)
{
    if (arreglo == null)
    {
        return -1;
    }

    for (int i = 0; i < arreglo.Length; i++)
    {
        if (arreglo[i] == objetivo)
        {
            return i;
        }
    }

    return -1;
}
