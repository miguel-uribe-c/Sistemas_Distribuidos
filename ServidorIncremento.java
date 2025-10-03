import java.io.*;
import java.net.*;

public class ServidorIncremento {
    public static void main(String[] args) {
        if (args.length != 1) {
            System.out.println("Uso: java ServidorIncremento <puerto>");
            System.exit(1);
        }

        int puerto = Integer.parseInt(args[0]);

        try (ServerSocket servidor = new ServerSocket(puerto)) {
            System.out.println("Servidor esperando conexión en puerto " + puerto + "...");
            Socket cliente = servidor.accept();
            System.out.println("Cliente conectado.");

            DataInputStream entrada = new DataInputStream(cliente.getInputStream());
            DataOutputStream salida = new DataOutputStream(cliente.getOutputStream());

            while (true) {
                int numero = entrada.readInt(); // recibe entero del cliente
                System.out.println("Recibido: " + numero);

                if (numero == 0) {
                    System.out.println("Cliente envió 0. Cerrando conexión...");
                    break;
                }

                int respuesta = numero + 1;
                salida.writeInt(respuesta); // envía entero incrementado
                System.out.println("Enviado: " + respuesta);
            }

            cliente.close();
        } catch (IOException e) {
            e.printStackTrace();
        }
    }
}