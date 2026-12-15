using System;
using System.IO;

class Ejercicio2
{
    static void Main()
    {
        Console.Write("Ingresa el nombre o ruta del archivo de texto: ");
        string ruta = Console.ReadLine() ?? "";

        StreamReader sr = null;

        try
        {
            sr = new StreamReader(ruta);
            string linea;
            int numeroLinea = 1;

            while ((linea = sr.ReadLine()) != null)
            {
                Console.WriteLine($"{numeroLinea}: {linea}");
                numeroLinea++;
            }
        }
        catch (FileNotFoundException)
        {
            Console.WriteLine("Error: El archivo especificado no existe.");
        }
        catch (IOException ex)
        {
            Console.WriteLine($"Error de entrada/salida: {ex.Message}");
        }
        finally
        {
            if (sr != null)
            {
                sr.Close();
            }
        }
    }
}
