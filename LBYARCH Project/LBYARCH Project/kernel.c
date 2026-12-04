float dotProductC(int n, float A[], float B[])
{
    float sum = 0.0f;
    int i;

    for (i = 0; i < n; i++)
    {
        sum += A[i] * B[i];
    }

    return sum;
}