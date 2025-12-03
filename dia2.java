
import java.util.*;

public class dia2 {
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

        // Caso 1: todos los dígitos iguales
        // char primer = numStr.charAt(0);
        // boolean todosIguales = true;
        // for (int j = 1; j < numStr.length(); j++) {
            // if (numStr.charAt(j) != primer) {
                // todosIguales = false;
                // break;
            // }
        // }
        // if (todosIguales) return true;

        // Caso 2: patrón repetido dos veces
        if (numStr.length() % 2 == 0) {
            int mitad = numStr.length() / 2;
            String parte1 = numStr.substring(0, mitad);
            String parte2 = numStr.substring(mitad);
            if (parte1.equals(parte2)) {
                return true;
            }
        }

        return false;
    }
}
