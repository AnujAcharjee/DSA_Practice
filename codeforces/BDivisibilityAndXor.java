package codeforces;
import java.util.Scanner;

public class BDivisibilityAndXor {
    public static void main(String[] args) {
        Scanner sc = new Scanner(System.in);

        int t = sc.nextInt();

        while (t-- > 0) {
            int n = sc.nextInt();
            int k = sc.nextInt();

            if (k > n + 1) {
                System.out.println("NO");
                continue;
            }

            System.out.println("YES");
            System.out.println(n + 1);

            System.out.print(1);

            long curr = 3;

            for (int i = 0; i < n; i++) {
                System.out.print(" " + curr);
                curr *= 2;
            }

            System.out.println();
        }

        sc.close();
    }
}