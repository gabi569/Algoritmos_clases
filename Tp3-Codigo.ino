using System;
using System.Collections.Generic;

namespace PixelStore
{
    // ==========================================
    // 1. DEFINICIÓN DE STRUCTS (MODELOS DE DATOS)
    // ==========================================
    public struct Videojuego
    {
        public int Id;
        public string Titulo;
        public double Precio;
        public int Stock;
    }

    public struct Cliente
    {
        public string Nombre;
        public int IdJuegoSolicitado;
    }

    // ==========================================
    // 2. MÓDULO DE INVENTARIO (ARRAYS + STRUCTS)
    // ==========================================
    public static class GestionInventario
    {
        public const int MAX_PRODUCTOS = 10;
        public static Videojuego[] Catalogo = new Videojuego[MAX_PRODUCTOS];
        public static int CantidadActual = 0;

        public static void InicializarCatalogo()
        {
            AgregarJuego(101, "The Legend of Zelda: TOTK", 69.99, 5);
            AgregarJuego(102, "Elden Ring", 59.99, 3);
            AgregarJuego(103, "Hollow Knight", 14.99, 10);
            AgregarJuego(104, "Cyberpunk 2077", 49.99, 2);
            AgregarJuego(105, "Super Mario Odyssey", 59.99, 4);
        }

        private static void AgregarJuego(int id, string titulo, double precio, int stock)
        {
            if (CantidadActual >= MAX_PRODUCTOS) return;

            Catalogo[CantidadActual] = new Videojuego
            {
                Id = id,
                Titulo = titulo,
                Precio = precio,
                Stock = stock
            };
            CantidadActual++;
        }

        public static void MostrarCatalogo()
        {
            Console.WriteLine("\n--- CATÁLOGO DE VIDEOJUEGOS ---");
            Console.WriteLine($"{"ID",-6} | {"TÍTULO",-28} | {"PRECIO",-10} | {"STOCK",-5}");
            Console.WriteLine(new string('-', 58));

            for (int i = 0; i < CantidadActual; i++)
            {
                Videojuego j = Catalogo[i];
                Console.WriteLine($"{j.Id,-6} | {j.Titulo,-28} | ${j.Precio,-9:F2} | {j.Stock,-5}");
            }
        }

        public static int BuscarIndicePorId(int id)
        {
            for (int i = 0; i < CantidadActual; i++)
            {
                if (Catalogo[i].Id == id)
                    return i;
            }
            return -1;
        }

        public static void BuscarPorTitulo()
        {
            Console.Write("\nIngrese parte del título a buscar: ");
            string filtro = Console.ReadLine()?.Trim().ToLower() ?? "";

            bool encontrado = false;
            for (int i = 0; i < CantidadActual; i++)
            {
                if (Catalogo[i].Titulo.ToLower().Contains(filtro))
                {
                    Console.WriteLine($"[ID: {Catalogo[i].Id}] {Catalogo[i].Titulo} - ${Catalogo[i].Precio:F2} (Stock: {Catalogo[i].Stock})");
                    encontrado = true;
                }
            }

            if (!encontrado)
                Console.WriteLine("No se encontraron videojuegos con ese criterio.");
        }

        public static bool DescontarStock(int indice)
        {
            if (indice < 0 || indice >= CantidadActual || Catalogo[indice].Stock <= 0)
                return false;

            // Al ser un struct dentro de un array, modificamos directamente la posición
            Catalogo[indice].Stock--;
            return true;
        }
    }

    // ==========================================
    // 3. MÓDULO DE GÓNDOLAS (MATRICES 2D)
    // ==========================================
    public static class GestionGondolas
    {
        private const int PASILLOS = 3;
        private const int ESTANTES = 4;
        // Almacena el ID del videojuego ubicado en cada celda (0 = espacio vacío)
        private static int[,] Mapa = new int[PASILLOS, ESTANTES];

        public static void InicializarMapa()
        {
            Mapa[0, 0] = 101;
            Mapa[0, 1] = 105;
            Mapa[1, 2] = 102;
            Mapa[2, 0] = 103;
            Mapa[2, 3] = 104;
        }

        public static void MostrarMapa()
        {
            Console.WriteLine("\n--- MAPA DE GÓNDOLAS (ID de Producto / 0 = Vacío) ---");
            Console.WriteLine("          Est. 0   Est. 1   Est. 2   Est. 3");
            for (int f = 0; f < PASILLOS; f++)
            {
                Console.Write($"Pasillo {f}: ");
                for (int c = 0; c < ESTANTES; c++)
                {
                    Console.Write($"[{Mapa[f, c],4}]  ");
                }
                Console.WriteLine();
            }
        }

        public static void ConsultarUbicacion()
        {
            Console.Write($"\nIngrese número de Pasillo (0 a {PASILLOS - 1}): ");
            if (!int.TryParse(Console.ReadLine(), out int fila) || fila < 0 || fila >= PASILLOS)
            {
                Console.WriteLine("Pasillo inválido.");
                return;
            }

            Console.Write($"Ingrese número de Estante (0 a {ESTANTES - 1}): ");
            if (!int.TryParse(Console.ReadLine(), out int col) || col < 0 || col >= ESTANTES)
            {
                Console.WriteLine("Estante inválido.");
                return;
            }

            int idProducto = Mapa[fila, col];
            if (idProducto == 0)
            {
                Console.WriteLine($"La ubicación [Pasillo {fila}, Estante {col}] se encuentra vacía.");
                return;
            }

            int indice = GestionInventario.BuscarIndicePorId(idProducto);
            if (indice != -1)
            {
                Videojuego juego = GestionInventario.Catalogo[indice];
                Console.WriteLine($"Ubicación [{fila},{col}]: {juego.Titulo} (ID: {juego.Id} | Stock: {juego.Stock})");
            }
        }
    }

    // ==========================================
    // 4. MÓDULO DE ATENCIÓN AL CLIENTE (COLAS)
    // ==========================================
    public static class GestionClientes
    {
        private static Queue<Cliente> ColaAtencion = new Queue<Cliente>();

        public static void RegistrarCliente()
        {
            Console.Write("\nNombre del cliente: ");
            string nombre = Console.ReadLine()?.Trim() ?? "";
            if (string.IsNullOrEmpty(nombre))
            {
                Console.WriteLine("El nombre no puede estar vacío.");
                return;
            }

            Console.Write("ID del videojuego que desea comprar: ");
            if (!int.TryParse(Console.ReadLine(), out int idJuego))
            {
                Console.WriteLine("ID inválido. Debe ser numérico.");
                return;
            }

            Cliente nuevoCliente = new Cliente
            {
                Nombre = nombre,
                IdJuegoSolicitado = idJuego
            };

            ColaAtencion.Enqueue(nuevoCliente);
            Console.WriteLine($"Cliente '{nombre}' agregado a la cola. Personas en espera: {ColaAtencion.Count}");
        }

        public static void MostrarEstadoCola()
        {
            Console.WriteLine($"\nClientes en espera: {ColaAtencion.Count}");
            if (ColaAtencion.Count > 0)
            {
                Cliente siguiente = ColaAtencion.Peek();
                Console.WriteLine($"Siguiente en ser atendido: {siguiente.Nombre} (Busca ID: {siguiente.IdJuegoSolicitado})");
            }
        }

        public static void AtenderYProcesarVenta()
        {
            if (ColaAtencion.Count == 0)
            {
                Console.WriteLine("\nNo hay clientes en la cola de atención.");
                return;
            }

            Cliente actual = ColaAtencion.Dequeue();
            Console.WriteLine($"\nAtendiendo a: {actual.Nombre}...");

            int indice = GestionInventario.BuscarIndicePorId(actual.IdJuegoSolicitado);
            if (indice == -1)
            {
                Console.WriteLine($"Venta cancelada: El ID de juego {actual.IdJuegoSolicitado} no existe en el catálogo.");
                return;
            }

            if (GestionInventario.DescontarStock(indice))
            {
                Videojuego comprado = GestionInventario.Catalogo[indice];
                Console.WriteLine($"¡Venta exitosa! Ticket: '{comprado.Titulo}' - Total cobrado: ${comprado.Precio:F2}");
                Console.WriteLine($"Stock restante de '{comprado.Titulo}': {comprado.Stock}");
            }
            else
            {
                Console.WriteLine($"Venta cancelada: Sin stock disponible para '{GestionInventario.Catalogo[indice].Titulo}'.");
            }
        }
    }

    // ==========================================
    // 5. PROGRAMA PRINCIPAL (MENÚ ESTRUCTURAL)
    // ==========================================
    public class Program
    {
        public static void Main(string[] args)
        {
            GestionInventario.InicializarCatalogo();
            GestionGondolas.InicializarMapa();

            int opcion;
            do
            {
                Console.WriteLine("\n==========================================");
                Console.WriteLine("        PIXELSTORE - GESTIÓN CENTRAL      ");
                Console.WriteLine("==========================================");
                Console.WriteLine("1. Ver catálogo e inventario");
                Console.WriteLine("2. Buscar videojuego por título");
                Console.WriteLine("3. Ver mapa de góndolas y consultar celda");
                Console.WriteLine("4. Registrar cliente en la cola");
                Console.WriteLine("5. Atender siguiente cliente y cobrar");
                Console.WriteLine("6. Salir");
                Console.Write("Seleccione una opción: ");

                if (!int.TryParse(Console.ReadLine(), out opcion))
                {
                    Console.WriteLine("Entrada inválida. Por favor ingrese un número del 1 al 6.");
                    continue;
                }

                switch (opcion)
                {
                    case 1:
                        GestionInventario.MostrarCatalogo();
                        break;
                    case 2:
                        GestionInventario.BuscarPorTitulo();
                        break;
                    case 3:
                        GestionGondolas.MostrarMapa();
                        GestionGondolas.ConsultarUbicacion();
                        break;
                    case 4:
                        GestionClientes.RegistrarCliente();
                        break;
                    case 5:
                        GestionClientes.MostrarEstadoCola();
                        GestionClientes.AtenderYProcesarVenta();
                        break;
                    case 6:
                        Console.WriteLine("Cerrando sistema PixelStore...");
                        break;
                    default:
                        Console.WriteLine("Opción fuera de rango (1-6).");
                        break;
                }

            } while (opcion != 6);
        }
    }
}
