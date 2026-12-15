using System;
using System.IO;

class Ejercicio1
{
    static void Main()
    {
        string ruta = "diario.txt";

        Console.Write("Ingresa tu nombre: ");
        string nombre = Console.ReadLine() ?? "";

        Console.Write("Ingresa tu frase favorita: ");
        string frase = Console.ReadLine() ?? "";

        using (StreamWriter sw = new StreamWriter(ruta, false))
        {
            sw.WriteLine("=== NOTA INICIAL ===");
            sw.WriteLine($"Nombre: {nombre}");
            sw.WriteLine($"Frase favorita: {frase}");
        }

        using (StreamWriter swAppend = new StreamWriter(ruta, true))
        {
            swAppend.WriteLine("=== REGISTRO DE FECHA ===");
            swAppend.WriteLine($"Fecha actual: {DateTime.Now}");
        }

        Console.WriteLine($"Datos guardados correctamente en '{ruta}'.");
    }
}
