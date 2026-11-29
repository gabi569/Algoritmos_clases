using System;
using System.Collections.Generic;

class Program
{
    static void Main()
    {
        Console.WriteLine("Introduce una palabra o frase:");
        string input = Console.ReadLine();

        Stack<char> pila = new Stack<char>();

        // Meter cada carácter en la pila
        foreach (char c in input)
        {
            pila.Push(c);
        }

        // Sacarlos uno a uno para construir la cadena invertida
        string invertida = "";
        while (pila.Count > 0)
        {
            invertida += pila.Pop();
        }

        Console.WriteLine($"Texto invertido: {invertida}");
    }
}
