import java.util.ArrayList;
import java.util.List;
import java.util.Scanner;

public class GFG_PODT {
    public static void main(String[] args) {
        Scanner sc = new Scanner(System.in);

        int n = sc.nextInt();

        ArrayList<Integer> arr = new ArrayList<>();
        for (int i = 0; i < n; i++) {
            arr.add(sc.nextInt());
        }

        Solution sol = new Solution();

        System.out.println(sol.minDecreasingSub(arr));
    } 
}

class Solution {
    // first index where arr[i] > x
    static int upper_bound(List<Integer> list, int x) {
        int low = 0, high = list.size();

        while (low < high) {
            int mid = low + (high - low) / 2;

            if (list.get(mid) <= x) {
                low = mid + 1;
            } else {
                high = mid;
            }
        }

        return low;
    }

    public int minDecreasingSub(ArrayList<Integer> arr) {

        // maintain last element of every subsequence
        List<Integer> list = new ArrayList<>();

        for (int x : arr) {
            int idx = upper_bound(list, x);
            
            // No subsequece found , start new subsequence
            if (idx == list.size()) {
                list.add(x);
            } else {
                // update the value at idx , now x is last element in that subseq
                list.set(idx, x);
            }
        }

        return list.size();
    }
}

// ------TC 1----
// 4
// 3 5 1 2
// output = 2

// ------TC 2----
// 3
// 3 3 3
// output = 3
