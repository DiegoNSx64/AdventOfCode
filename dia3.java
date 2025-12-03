import java.util.*;
/**
 * Write a description of class dia3 here.
 *
 * @author (your name)
 * @version (a version number or a date)
 */
public class dia3 {
    public static int[] getmax(int[] aux){
        int max = aux[0];
        int puntero = 0;
        int[] sol = new int[2];
        for(int j = 1;j<aux.length;j++){
                int aspirante = aux[j];
                if(aspirante > max){
                    max = aspirante;
                    puntero = j;
                }
            }        
        sol[0] = max;
        sol[1] = puntero;
        return sol;
    }
    
    
    public static void main(String[] args){
        Scanner scanner = new Scanner(System.in);
        int sol= 0;
        while(scanner.hasNext()){
            String linea = scanner.nextLine();
            //System.out.println(linea.length());
            //las filas de numeros son de 100 elementos
            int[] aux = new int[linea.length()];
            //ArrayList<Integer> aux = new ArrayList<>();
            for(int i = 0;i<linea.length();i++){
                aux[i] = Character.getNumericValue(linea.charAt(i));
            }
            int[] res = (getmax(aux)) ;
            if(res[1]==linea.length()-1){
                aux[linea.length()-1] = 0;
                int[] res2 = (getmax(aux)) ;
                sol = sol + (res2[0]*10) + res[0];
            }else if(res[1] == 0){
                aux[0] = 0;
                int[] res2 = (getmax(aux)) ;
                sol = sol + res2[0] + (res[0]*10);
            }else{
                for(int g = 0; g <= res[1];g++){
                    aux[g] = 0;
                }
                int[] res2 = (getmax(aux)) ;
                sol = sol + (res[0]*10) + res2[0];
            }
        }
        scanner.close();
        System.out.println(sol);
    }
}
