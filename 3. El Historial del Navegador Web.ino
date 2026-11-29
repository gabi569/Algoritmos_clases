using System;
using System.Collections.Generic;

class Program
{
    static void Main()
    {
        Stack<string> historial = new Stack<string>();
        string paginaActual = "Página de inicio";

        while (true)
        {
            Console.WriteLine($"\nEstás en: {paginaActual}");
            Console.WriteLine("Escribe una URL para visitar, 'atras' para regresar, o 'salir' para terminar:");
            string comando = Console.ReadLine()?.Trim() ?? "";

            if (comando.Equals("salir", StringComparison.OrdinalIgnoreCase))
            {
                break;
            }
            else if (comando.Equals("atras", StringComparison.OrdinalIgnoreCase))
            {
                if (historial.Count > 0)
                {
                    paginaActual = historial.Pop();
                }
                else
                {
                    Console.WriteLine("-> No hay páginas anteriores en el historial.");
                }
            }
            else
            {
                // Guardamos la página actual antes de movernos a la nueva
                historial.Push(paginaActual);
                paginaActual = comando;
            }
        }
    }
}
