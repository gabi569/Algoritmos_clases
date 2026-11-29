using System;
using System.Collections.Generic;

class Program
{
    static bool EstaBalanceado(string expresion)
    {
        Stack<char> pila = new Stack<char>();

        foreach (char c in expresion)
        {
            if (c == '(')
            {
                pila.Push(c);
            }
            else if (c == ')')
            {
                // Si encontramos ')' pero la pila está vacía, hay un error
                if (pila.Count == 0)
                {
                    return false;
                }
                pila.Pop();
            }
        }

        // Si la pila está vacía al final, los paréntesis están balanceados
        return pila.Count == 0;
    }

    static void Main()
    {
        string expr1 = "((a + b) * (c - d))";
        string expr2 = "((a + b)";

        Console.WriteLine($"¿'{expr1}' está balanceada? {EstaBalanceado(expr1)}");
        Console.WriteLine($"¿'{expr2}' está balanceada? {EstaBalanceado(expr2)}");
    }
}
