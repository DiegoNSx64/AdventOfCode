import java.util.*;
public class CopyOfdia1 {
   
    public static void main(String[] args) {
        Scanner scanner = new Scanner(System.in);
        ArrayList<Character> uno = new ArrayList<>();
        ArrayList<Integer> dos = new ArrayList<>();
        System.out.println("Introduce los valores");
        
        String linea = scanner.nextLine();
        
        for (int i = 0; i < linea.length(); i++) { 
            char letra = linea.charAt(i); 
            if (Character.isLetter(letra)) {
                uno.add(letra); int j = i + 1;
                StringBuilder tres = new StringBuilder(); 
                while (j < linea.length() && Character.isDigit(linea.charAt(j))) { 
                    tres.append(linea.charAt(j)); j++; 
                }
                int numero = Integer.parseInt(tres.toString()); 
                dos.add(numero); i = j - 1; // se resta uno porque cuando acaba el bucle le suma uno y como en el while lo dejas ya en una posición por delante de los numeros, si no le restara , se quedaria dos posiciones por delante, pasandose ese dígito. }
            }
        }
        int ini = 50;  // posición inicial del dial
        int sol = 0;   // contador de cruces por 0
        
        for (int i = 0; i < uno.size(); i++) {
            int aux = dos.get(i);
            for(int j = aux; j >= 100; j -= 100){
                sol++;
                System.out.println("pasa por 0");
                
            }
            //System.out.println("ini vale: " +ini);
            if (uno.get(i) == 'L') { 
                if(ini > (dos.get(i))%100){ 
                    ini-=(dos.get(i)%100);
                    //System.out.println("ini vale" +ini);
                }else if(ini == (dos.get(i))%100){
                    sol++;
                    ini =0;
                    //System.out.println("ini se queda en 0");
                }
                else{
                    if(ini != 0){ini = (100 + (ini - (dos.get(i)%100)));
                    sol++;
                    System.out.println("Acaba de pasar por 0");
                }
                    else{ini = (100 + (ini - (dos.get(i)%100)));
                       // System.out.println("ini vale: " + ini);
                    }
                }
            }
            else{
                if((100 - ini) > (dos.get(i))%100){
                    ini += dos.get(i)%100;
                    //System.out.println("ini vale: " + ini);
                }else if((100 - ini) == (dos.get(i))%100){
                    sol++;
                    ini = 0;
                    //System.out.println("ini se queda en 0");
                }
                else{
                    ini = (ini + (dos.get(i)))%100;
                    sol++;
                    System.out.println("pasa por 0");
                }
            }
            System.out.println("Está en: "+ini);
            //if(ini == 0){sol++;}
        }
        System.out.println(sol);
        scanner.close();
    }
}    
