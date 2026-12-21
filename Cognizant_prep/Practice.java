import java.text.DecimalFormat;
import java.util.*;

// For taking input : Scanner sc = new Scanner(System.in); and  alwas sc.close() on return

public class Practice {

  // ==== How to deal with decimals | nextDouble | DecimalFormat ====

  static void fuel_consumption() {

    DecimalFormat df2 = new DecimalFormat("0.00"); // used to format decimal in java
    Scanner sc = new Scanner(System.in);

    System.out.println("Enter the no of liters to fill the tank");
    double lt = sc.nextDouble();

    if (lt < 1) {
      System.out.println(lt + " is an Invalid Input");
      sc.close();
      return;
    }

    System.out.println("Enter the distance covered");
    double dis = sc.nextDouble();

    if (dis < 1) {
      System.out.println(dis + " is an Invalid Input");
      sc.close();
      return;
    }

    double hundred = (lt / dis) * 100;

    System.out.println("Liters/100KM");
    System.out.println(df2.format(hundred));

    double miles = dis * 0.6214;
    double gallons = lt * 0.2642;

    double mg = miles / gallons;

    System.out.println("Miles/gallons");
    System.out.println(df2.format(mg));

    sc.close();
  }

  static void total_cost_of_tickets() {
    Scanner sc = new Scanner(System.in);
    DecimalFormat df2 = new DecimalFormat("0.00");

    int noTicket;
    String refreshment, coupon_code, circle;
    double cost, total = 0;

    System.out.println("Enter the no of ticket:");
    noTicket = sc.nextInt();

    System.out.println("Do you want refreshment:");
    refreshment = sc.next();

    System.out.println("Do you have coupon code:");
    coupon_code = sc.next();

    System.out.println("Enter the circle:");
    circle = sc.next();

    if (circle.charAt(0) == 'k')
      cost = 75 * noTicket;
    else if (circle.charAt(0) == 'q')
      cost = 150 * noTicket;
    else {
      System.out.println("Invalid Input");
      sc.close();
      return;
    }

    // Convert percentage in to decimal
    total = cost;
    if (noTicket > 20)
      cost = cost - ((0.1) * cost);
    total = cost;
    if (coupon_code.charAt(0) == 'y')
      total = cost - ((0.02) * cost);
    if (refreshment.charAt(0) == 'y')
      total += (noTicket * 50);
    System.out.println("Ticket cost:" + df2.format(total));

    sc.close();
  }

  // ==== Square root rule O(root(n)) | There is another O(6k +- 1) - check notes
  // ====
  static void print_all_primes_in_range() {
    Scanner sc = new Scanner(System.in);

    int a, b;
    a = sc.nextInt();
    b = sc.nextInt();

    sc.close();

    if (a <= 0 || b <= 0 || a >= b) {
      System.out.println("Invalid reange");
      return;
    }

    while (a <= b) {

      boolean flag = false;

      if (a == 1) {
        a++;
        continue;
      }

      for (int i = 2; i <= a / i; i++) {
        if (a % i == 0) {
          flag = true;
          break;
        }
      }

      if (flag == true) {
        a++;
        continue;
      }

      System.out.print(a + " ");
      a++;
    }
  }

  // ==== Check a numbe palindrome or not with out converting to string ====
  static void check_palindrome() {
    Scanner sc = new Scanner(System.in);

    int n = sc.nextInt();
    sc.close();

    int sum = 0, temp = n, r;

    if (n > -1) {
      while (n > 0) {
        r = n % 10;
        sum = (sum * 10) + r;
        n = n / 10;
      }
      if (temp == sum)
        System.out.println("Palindrome");
      else
        System.out.println("Not a Palindrome");
    } else {
      System.out.println("Invalid Input");
    }
  }

  // Find longest word in a string and print all the words with common length;
  // handle spaces and full stops in string

  static void find_longest_word() {
    Scanner sc = new Scanner(System.in);

    String s = sc.nextLine();
    sc.close();

    // Find the length of longest string
    int maxStr = 0, currStr = 0;

    for (char c : s.toCharArray()) {

      if (c != ' ' && c != '.' && c != ',') {
        currStr++;
        continue;
      }
      ;

      if (currStr > 0) {
        maxStr = Math.max(maxStr, currStr);
      }

      currStr = 0;
    }

    // Check last word
    maxStr = Math.max(maxStr, currStr);

    System.out.println("Maximum word length: " + maxStr);

    // Second pass: Print all longest words
    String word = "";

    for (char c : s.toCharArray()) {

      if (c != ' ' && c != '.' && c != ',') {
        word += c;
        continue;
      }

      if (word.length() == maxStr && maxStr > 0) {
        System.out.println(word);
      }

      word = "";
    }

    // Check the last word
    if (word.length() == maxStr && maxStr > 0) {
      System.out.println(word);
    }

  }

  public static void main(String[] args) {
    // fuel_consumption();
    // total_cost_of_tickets();
    // print_all_primes_in_range();
    find_longest_word();
  }
}
