/*
    Q = {[a_0, b_0], ..., [a_m, b_m]} |Q| = m
    A[1,n] |A| = n

    // Init P[1,n]. O(n) time, O(n) space. 
    P[1,n] = {(0,1), ..., (0,n)}
    for (a,b) in Q do 
        P[a].first += 1
        if b < n then 
            P[b+1].first -= 1
    for i=2 to n do 
        P[i].first += P[i-1].first

    sort(A, decreasing) // O(n log n)
    sort(P, based on P.first, decreasing) // O(n log n) if we use a comparison based sorting algorithm. if we use counting sort then 
                                          // we get O(m + n) time and space complexities, since each 0 <= P[i] <= m.

    for i = 1 to n do 
        tmp = A[P[i].second]
        A[P[i].second] = A[i]
        A[i] = tmp
*/


int main(void) 
{

    return 0;
}