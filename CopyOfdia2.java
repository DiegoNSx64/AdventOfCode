
import java.util.*;

public class CopyOfdia2 {
    public static void main(String[] args) {
        Scanner scanner = new Scanner(System.in);
        System.out.println("Introduce los rangos (ej: 11-22,95-115,998-1012):");
        String linea = scanner.nextLine();
        String[] rangos = linea.split(",");
        long resultado = 0;

        for (String rango : rangos) {
            String[] limites = rango.split("-");
            long inicio = Long.parseLong(limites[0]);
            long fin = Long.parseLong(limites[1]);

            for (long i = inicio; i <= fin; i++) {
                if (esRepetido(i)) {
                    resultado += i;
                    System.out.println("Número inválido: " + i);
                }
            }
        }

        scanner.close();
        System.out.println("Suma total: " + resultado);
    }

    private static boolean esRepetido(long numero) {
        String numStr = String.valueOf(numero);
        int len = numStr.length();

        // Probar todos los tamaños de patrón posibles
        for (int size = 1; size <= len / 2; size++) {
            if (len % size == 0) { // Solo si el tamaño divide la longitud
                String patron = numStr.substring(0, size);
                StringBuilder repetido = new StringBuilder();
                int repeticiones = len / size;
                for (int i = 0; i < repeticiones; i++) {
                    repetido.append(patron);
                }
                if (repetido.toString().equals(numStr)) {
                    return true; // El número es inválido
                }
            }
        }

        return false; // No se encontró patrón repetido


        
    }
}
