package codeforces;
import java.util.Scanner;

public class AStickyKey {
    public static void main(String[] args) {
        Scanner sc = new Scanner(System.in);

        int t = sc.nextInt();

        while (t-- > 0) {
            int n = sc.nextInt();
            String s = sc.next();

            int ans = 0;

            for (int i = 0; i < n; i++) {
                if (s.charAt(i) == s.charAt(i + 1)) {
                    if (i == 0 || s.charAt(i) != s.charAt(i - 1)) {
                        ans++;
                    }
                }
            }

            System.out.println(ans);
        }

        sc.close();
    }
}