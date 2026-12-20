package Monotonic_Stack_Queue;
import java.util.Stack;

public class Leetcode84 {
    public static void main(String[] args) {

        int[] heights = new int[]{2, 1, 5, 6, 2, 3};
        Solution84 sol = new Solution84();

        System.out.println(sol.largestRectangleArea(heights));
    }
}

class Solution84 {
    public int largestRectangleArea(int[] arr) {
        int n = arr.length;
        int maxArea = Integer.MIN_VALUE;

        int[] pse = getPSE(arr);
        int[] nse = getNSE(arr);

        for (int i = 0; i < n; i++) {
            int left = pse[i];
            int right = nse[i];

            maxArea = Math.max(maxArea, arr[i] * (right - left - 1));
        }

        return maxArea;
    }

    private int[] getPSE(int[] arr) {
        int n = arr.length;

        int[] pse = new int[n];
        Stack<Integer> st = new Stack<>();

        for (int i = 0; i < n; i++) {
            
            while (!st.isEmpty() && arr[st.peek()] > arr[i]) {
                st.pop();
            }

            pse[i] = st.isEmpty() ? -1 : st.peek();
            st.push(i);
        }

        return pse;
    }

    private int[] getNSE(int[] arr) {
        int n = arr.length;

        int[] nse = new int[n];
        Stack<Integer> st = new Stack<>();

        for (int i = n-1; i >= 0; i--) {
            
            while (!st.isEmpty() && arr[st.peek()] >= arr[i]) {
                st.pop();
            }

            nse[i] = st.isEmpty() ? n : st.peek();
            st.push(i);
        }

        return nse;
    }
}