#include <iostream>
#include <iomanip>
#include <cstdlib>
#include <ctime>

using namespace std;


void print_array(int* arr, int arr_size);
void bubble_sort(int* arr, int arr_size);
int digits(int n);
int** allocate_matrix(int rows, int cols);
void free_matrix(int** arr, int rows, int cols);
void print_matrix(int** arr, int rows, int cols);
void populate_matrix(int** arr, int rows, int cols);


string dbg_str_arr(int* arr, int arr_size) {
    string res = "";

    for (int i=0; i<arr_size; i++) {
        res += to_string(arr[i]) + " ";
    }
    return res;
}


int digits(int n) {
    int res = 1;
    int tmp = 10;

    if (n < 0) {
        res++;
        n *= -1;
    }

    while (n >= tmp) {
        res++;
        tmp *= 10;
    }

    return res;
}


int** allocate_matrix(int rows, int cols) {
    int** arr = new int*[rows];
    for (int r=0; r<rows; r++) arr[r] = new int[cols];
    return arr;
}


void free_matrix(int** arr, int rows, int cols) {
    for (int r=0; r<rows; r++) delete[] arr[r];
    delete[] arr;
}


void print_matrix(int** arr, int rows, int cols) {
    int tmp_cs;  // tmp col size
    int* col_sizes = new int[cols];
    for (int i=0; i<cols; i++) col_sizes[i] = 0;

    // determine column sizes
    for (int r=0; r<rows; r++) {
        for (int c=0; c<cols; c++) {
            tmp_cs = digits(arr[r][c]);
            if (tmp_cs > col_sizes[c]) col_sizes[c] = tmp_cs;
        }
    }

    // print array
    for (int r=0; r<rows; r++) {
        for (int c=0; c<cols; c++) {
            cout << left << setw(col_sizes[c]) << arr[r][c] << " ";
        }
        cout << "\n";
    }
}


void populate_matrix(int** arr, int rows, int cols) {
    int tmp;

    for (int r=0; r<rows; r++) {
        for (int c=0; c<cols; c++) {
            cout << "Enter value for cell [" << r+1 << ", " << c+1 << "]: ";
            cin >> tmp;
            arr[r][c] = tmp;
        }
    }
}


void print_array(int* arr, int arr_size) {
    for (int i=0; i<arr_size; i++) {
        cout << arr[i] << " ";
    }
    cout << "\n";
}


void bubble_sort(int* arr, int arr_size) {
    int tmp;

    for (int i=0; i<arr_size; i++) {
        for (int j=0; j<arr_size-i-1; j++) {
            if (arr[j+1] < arr[j]) {
                tmp = arr[j+1];
                arr[j+1] = arr[j];
                arr[j] = tmp;
            }
        }
    }
}


void task_1(void) {
    const int arr_size = 10;
    int arr[arr_size];
    int tmp;

    // ask user for 10 values

    for (int i=0; i<arr_size; i++) {
        cout << "Enter " << i+1 << ". value: ";
        cin >> tmp;
        arr[i] = tmp;
    }
    cout << endl;

    // display the values in reverse order
    for (int i=arr_size-1; i>=0; i--) {
        cout << i+1 << ". value: " << arr[i] << "\n";
    }
    cout << endl;
}


void task_2(void) {
    // to compute any amount of fibonacci's number we need
    // 2 variables to save two consecutive fibonacci's sequence
    // numbers (plus one additional temporary for computing)
    int next, count, i;
    int arr[2];
    arr[0] = 0;
    arr[1] = 1;

    cout << "Enter amount of fib. nums to compute (past 0, 1): ";
    cin >> count;

    if (count > 1) {
        cout << "0. -> " << arr[0] << "\n";
        cout << "1. -> " << arr[1] << "\n";
    } else if (count > 0) {
        cout << "0. -> " << arr[0] << "\n";
    } else {
        // user picked to compute & display < 0 numbers - just exit early
        return;
    }

    i = 0;
    while (i < count) {
        next = arr[0] + arr[1];
        arr[0] = arr[1];
        arr[1] = next;

        cout << 2+i << ". -> " << next << "\n";
        i++;
    }
    cout << endl;
}


void task_3(void) {
    const int arr_size = 10;
    int arr[arr_size];
    int sum = 0, lower_count = 0;
    int arr_min, arr_max;
    float avg;

    srand(time(NULL));
    cout << fixed << setprecision(2);
    cout << "array: ";
    // compute mean
    for (int i=0; i<arr_size; i++) {
        arr[i] = rand();
        sum += arr[i];
        cout << arr[i] << " ";
    }
    cout << "\n";
    avg = static_cast<float>(sum) / static_cast<float>(arr_size);

    // now assign viable values to min and max
    arr_min = arr[0];
    arr_max = arr[0];

    // find & count elements lower than the avg
    for (int i=0; i<arr_size; i++) {
        if (static_cast<float>(arr[i]) < avg) lower_count++;
    }

    // find min and max elements
    for (int i=0; i<arr_size; i++) {
        if (arr[i] < arr_min) arr_min = arr[i];
        if (arr[i] > arr_max) arr_max = arr[i];
    }

    cout << "average: " << avg << "\n";
    cout << "count of elements lower than avg: " << lower_count << "\n";
    cout << "min: " << arr_min << "\n";
    cout << "max: " << arr_max << "\n";
}


void task_4(void) {
    int rows, cols, tmp, tmp_cs;

    cout << "Enter amount of rows: ";
    cin >> rows;
    cout << "Enter amount of columns: ";
    cin >> cols;

    // validate input
    if (rows < 1 || cols < 1) {
        cout << "Invalid dimensions: " << rows << "x" << cols << "\n";
        cout << "Must be at least 1x1" << endl;
        return;
    }

    int** arr = allocate_matrix(rows, cols);

    populate_matrix(arr, rows, cols);
    cout << "\n";

    print_matrix(arr, rows, cols);
    cout << endl;

    free_matrix(arr, rows, cols);
}


void task_5(void) {
    const int arr_size = 10;
    int arr[arr_size] = { 0 };
    int count, tmp, arr_min, arr_max, arr_sum;
    float arr_avg;

    cout << "Enter array size [0-10]: ";
    cin >> count;

    for (int i=0; i<count; i++) {
        cout << "Enter " << i+1 << ". value: ";
        cin >> tmp;
        arr[i] = tmp;
    }
    cout << "\n";

    arr_min = arr[0];
    arr_max = arr[0];
    arr_sum = 0;
    for (int i=0; i<arr_size; i++) {
        if (arr[i] < arr_min) arr_min = arr[i];
        if (arr[i] > arr_max) arr_max = arr[i];
        arr_sum += arr[i];
    }
    arr_avg = static_cast<float>(arr_sum) / static_cast<float>(arr_size);

    for (int i=0; i<arr_size; i++) {
        cout << arr[i] << " ";
    }
    cout << "\n";

    cout << "Avg: " << arr_avg << "\n";
    cout << "Min: " << arr_min << "\n";
    cout << "Max: " << arr_max << "\n";
    cout << endl;
}


void task_6(void) {
    const int arr_size = 10;
    int arr[arr_size] = { 0 };
    int lucky_num, count;
    int i = 0;

    srand(time(NULL));

    while (i < arr_size) {
        arr[i] = rand() % 11;
        cout << arr[i] << " ";
        i++;
    }
    cout << "\n";
    lucky_num = rand() % 11;

    for (i=0; i<arr_size; i++) {
        if (arr[i] == lucky_num) count++;
    }

    cout << "Lucky number (" << lucky_num << ") has appeared " << count << " times" << endl;
}


void task_7(void) {
    int dims;

    cout << "Enter matrix dimensions: ";
    cin >> dims;

    int** arr1 = allocate_matrix(dims, dims);
    int** arr2 = allocate_matrix(dims, dims);
    int** sum_matrix = allocate_matrix(dims, dims);

    cout << "Populate 1. Matrix\n";
    populate_matrix(arr1, dims, dims);
    cout << "Populate 2. Matrix\n";
    populate_matrix(arr2, dims, dims);
    cout << "\n";

    cout << "Matrix 1:\n";
    print_matrix(arr1, dims, dims);
    cout << "\n";

    cout << "Matrix 2:\n";
    print_matrix(arr2, dims, dims);
    cout << "\n";

    // sum matrices
    for (int r=0; r<dims; r++) {
        for (int c=0; c<dims; c++) {
            sum_matrix[r][c] = arr1[r][c] + arr2[r][c];
        }
    }
    cout << "Sum:\n";
    print_matrix(sum_matrix, dims, dims);

    free_matrix(arr1, dims, dims);
    free_matrix(arr2, dims, dims);
    free_matrix(sum_matrix, dims, dims);
}


void task_8(void) {
    int dims, tmp;

    cout << "Enter matrix dimensions: ";
    cin >> dims;

    int** arr1 = allocate_matrix(dims, dims);
    int** arr2 = allocate_matrix(dims, dims);
    int** product_matrix = allocate_matrix(dims, dims);

    cout << "Populate 1. Matrix\n";
    populate_matrix(arr1, dims, dims);
    cout << "Populate 2. Matrix\n";
    populate_matrix(arr2, dims, dims);
    cout << "\n";

    cout << "Matrix 1:\n";
    print_matrix(arr1, dims, dims);
    cout << "\n";

    cout << "Matrix 2:\n";
    print_matrix(arr2, dims, dims);
    cout << "\n";

    // multiply matrices
    for (int r=0; r<dims; r++) {
        for (int c=0; c<dims; c++) {
            tmp = 0;
            for (int i=0; i<dims; i++) {
                tmp += arr1[r][i] * arr2[i][c];
            }
            product_matrix[r][c] = tmp;
        }
    }
    cout << "Dot product:\n";
    print_matrix(product_matrix, dims, dims);

    free_matrix(arr1, dims, dims);
    free_matrix(arr2, dims, dims);
    free_matrix(product_matrix, dims, dims);
}


void task_9(void) {
    int dims, diag_sum;
    cout << "Enter matrix dimensions: ";
    cin >> dims;

    int** arr = allocate_matrix(dims, dims);

    cout << "Populate matrix\n";
    populate_matrix(arr, dims, dims);
    cout << "\n";

    print_matrix(arr, dims, dims);
    cout << "\n";

    diag_sum = 0;
    for (int i=0; i<dims; i++) {
        diag_sum += arr[i][i];
    }

    cout << "Diagonal sum: " << diag_sum << endl;
}


void task_10(void) {
    const int arr_size = 10;
    int tmp;
    int arr[arr_size];

    for (int i=0; i<arr_size; i++) {
        cout << "Enter " << i+1 << ". value: ";
        cin >> tmp;
        arr[i] = tmp;
    }
    cout << "\n";
    print_array(arr, arr_size);

    bubble_sort(arr, arr_size);
    print_array(arr, arr_size);
}


int main(void) {
    // task_1();
    //task_2();
    //task_3();
    //task_4();
    //task_5();
    //task_6();
    //task_7();
    //task_8();
    //task_9();
    task_10();

    return 0;
}
