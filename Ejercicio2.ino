static int productoEscalar(int[] a, int[] b)
{
    if (a == null || b == null)
    {
        throw new ArgumentNullException("Los arreglos no pueden ser nulos.");
    }

    if (a.Length != b.Length)
    {
        throw new ArgumentException("Los arreglos deben tener el mismo tamaño.");
    }

    int suma = 0;
    for (int i = 0; i < a.Length; i++)
    {
        suma += a[i] * b[i];
    }

    return suma;
}
