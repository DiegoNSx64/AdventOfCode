
import java.util.*;

public class CopyOfdia3 {
    public static void main(String[] args) {
        Scanner scanner = new Scanner(System.in);
        long sol = 0;
        while (scanner.hasNext()) {
            String linea = scanner.nextLine();
            int k = 12; // cantidad de dígitos que queremos
            int n = linea.length();
            int toRemove = n - k; // cuántos dígitos podemos eliminar

            Deque<Character> stack = new ArrayDeque<>();

            for (char c : linea.toCharArray()) {
                while (!stack.isEmpty() && toRemove > 0 && stack.peekLast() < c) {
                    stack.removeLast();
                    toRemove--;
                }
                stack.addLast(c);
            }

            // Si aún faltan por eliminar
            while (toRemove > 0) {
                stack.removeLast();
                toRemove--;
            }

            // Construir el resultado con los primeros k dígitos
            StringBuilder result = new StringBuilder();
            int count = 0;
            for (char c : stack) {
                if (count == k) break;
                result.append(c);
                count++;
            }
            sol += Long.parseLong(result.toString());
            //System.out.println(result.toString());
        }
        scanner.close();
        System.out.println(sol);
    }
}
