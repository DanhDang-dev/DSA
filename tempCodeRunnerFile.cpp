        if (n > right || (m <= mid && a[m] < a[n]))
        {
            temp[k] = a[m];
            k++;
            m++;
        }
        else
        {
            temp[k] = a[n];
            k++;
            n++;