using System;
using System.IO;
using System.Text;

class Ejercicio4
{
    static void Main()
    {
        string ruta = "tabla_multiplicar.txt";
        int numero = 7;

        using (StreamWriter sw = new StreamWriter(ruta, false, Encoding.UTF8))
        {
            sw.WriteLine($"Tabla de multiplicar del {numero}");

            for (int i = 1; i <= 10; i++)
            {
                int resultado = numero * i;
                sw.Write(resultado);

                if (i < 10)
                {
                    sw.Write(" - ");
                }
            }

            sw.WriteLine();
        }

        Console.WriteLine($"Archivo '{ruta}' generado con codificación UTF-8.");
    }
}
