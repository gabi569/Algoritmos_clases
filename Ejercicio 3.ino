using System;
using System.IO;

class Ejercicio3
{
    static void Main()
    {
        string ruta = "diario.txt";

        if (!File.Exists(ruta))
        {
            Console.WriteLine($"No se encontró '{ruta}'. Ejecuta primero el Ejercicio 1.");
            return;
        }

        using (StreamReader sr = new StreamReader(ruta))
        {
            if (sr.Peek() == -1)
            {
                Console.WriteLine("El archivo está vacío.");
                return;
            }

            string contenido = sr.ReadToEnd();
            int totalCaracteres = contenido.Length;
            string[] palabras = contenido.Split(
                new char[] { ' ', '\t', '\r', '\n' },
                StringSplitOptions.RemoveEmptyEntries
            );

            Console.WriteLine("--- CONTENIDO DEL ARCHIVO ---");
            Console.WriteLine(contenido);
            Console.WriteLine("--- ESTADÍSTICAS ---");
            Console.WriteLine($"Cantidad total de caracteres: {totalCaracteres}");
            Console.WriteLine($"Cantidad total de palabras: {palabras.Length}");
        }
    }
}
