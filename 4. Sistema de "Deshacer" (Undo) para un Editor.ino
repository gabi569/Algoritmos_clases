using System;
using System.Collections.Generic;

class Accion
{
    public string TextoAgregado { get; set; } = "";
}

class Program
{
    static void Main()
    {
        string textoPrincipal = "";
        Stack<Accion> pilaDeshacer = new Stack<Accion>();

        while (true)
        {
            Console.WriteLine($"\nTexto actual: \"{textoPrincipal}\"");
            Console.WriteLine("Comandos: [escribir texto] | [deshacer] | [salir]");
            Console.Write("Ingrese comando: ");
            string input = Console.ReadLine() ?? "";

            if (input.Equals("salir", StringComparison.OrdinalIgnoreCase)) break;

            if (input.Equals("deshacer", StringComparison.OrdinalIgnoreCase))
            {
                if (pilaDeshacer.Count > 0)
                {
                    Accion ultimaAccion = pilaDeshacer.Pop();
                    
                    // Removemos el texto agregado al final si coincide
                    if (textoPrincipal.EndsWith(ultimaAccion.TextoAgregado))
                    {
                        textoPrincipal = textoPrincipal.Substring(0, textoPrincipal.Length - ultimaAccion.TextoAgregado.Length);
                    }
                    Console.WriteLine("-> Acción deshecha con éxito.");
                }
                else
                {
                    Console.WriteLine("-> No hay acciones para deshacer.");
                }
            }
            else if (input.StartsWith("escribir ", StringComparison.OrdinalIgnoreCase))
            {
                string textoAEscribir = input.Substring(9);
                textoPrincipal += textoAEscribir;
                pilaDeshacer.Push(new Accion { TextoAgregado = textoAEscribir });
                Console.WriteLine("-> Texto agregado.");
            }
            else
            {
                Console.WriteLine("-> Comando no reconocido.");
            }
        }
    }
}
