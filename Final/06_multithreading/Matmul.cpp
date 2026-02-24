#include <iostream>
#include <thread>
#include <vector>
#include <mutex>

//Understand the Amdhal's Law

//The version 1 of the matrix multiplication, it just locks every sequence to adding the multiplied result
//Locking the matrix C itself.

//Version 2 - Fine Grained Locking
class Matrix2
{
public:
    Matrix2(int dim) : dim(dim)
    {
        elem = new int*[dim];
        m = new std::mutex*[dim];
        for (int i = 0; i < dim; i++) //Matrix initialization
        {
            elem[i] = new int[dim];
            m[i] = new std::mutex[dim]; //Initialize the mutex for every element
            for (int j = 0; j < dim; j++)
            {
                elem[i][j] = 0;
            }
        }
    }
    friend void matmul2_ij(const Matrix2& A, const Matrix2& B, Matrix2& C, int k);
    int** get_elem(){
        return elem;
    }

private:
    int dim;
    int** elem;
    std::mutex** m;
};

void matmul2_ij(const Matrix2& A, const Matrix2& B, Matrix2& C, int k)
{
    for (int i = 0; i < A.dim; i++)
    {
        for (int j = 0; j < A.dim; j++)
        {
            C.m[i][j].lock(); //Lock the one element
            C.elem[i][j] += A.elem[i][k] * B.elem[k][j]; //No race condition for 
            C.m[i][j].unlock();
        }
    }
}


//Version 3 - Coarse Grained Locking
//Using a mutex for each row.
class Matrix3
{
public:
    Matrix3(int dim) : dim(dim)
    {
        elem = new int*[dim];
        m = new std::mutex[dim]; //Declaring mutex for each rows
        for (int i = 0; i < dim; i++)
        {
            elem[i] = new int[dim];
            for (int j = 0; j < dim; j++)
            {
                elem[i][j] = 0;
            }
        }
    }
    friend void matmul3_ij(const Matrix3& A, const Matrix3& B, Matrix3& C, int k);
    int** get_elem(){
        return elem;
    }

private:
    int dim;
    int** elem;
    std::mutex* m; // Comment indicating lock per C row
};

void matmul3_ij(const Matrix3& A, const Matrix3& B, Matrix3& C, int k)
{
    for (int i = 0; i < A.dim; i++)
    {
        C.m[i].lock();
        for (int j = 0; j < A.dim; j++)
        {
            C.elem[i][j] += A.elem[i][k] * B.elem[k][j];
        }
        C.m[i].unlock();
    }
}

//Ideal Version
class Matrix
{
public:
    Matrix(int dim) : dim(dim)
    {
        elem = new int*[dim];
        for (int i = 0; i < dim; i++) //Matrix initialization
        {
            elem[i] = new int[dim];
            for (int j = 0; j < dim; j++)
            {
                elem[i][j] = 0;
            }
        }
    }
    friend void matmul_jk(const Matrix& A, const Matrix& B, Matrix& C, int i);
    int** get_elem(){
        return elem;
    }

private:
    int dim;
    int** elem;
};

void matmul_jk(const Matrix& A, const Matrix& B, Matrix& C, int i)
{
    for (int k = 0; k < A.dim; k++)
    {
        for (int j = 0; j < A.dim; j++)
        {
            C.elem[i][j] += A.elem[i][k] * B.elem[k][j];
        }
    }
}


int main(){
    //Version 2
    const int dim = 10;
    Matrix2 A2(dim);
    Matrix2 B2(dim);
    Matrix2 C2(dim);
    for(int i=0;i<dim;i++){
        for(int j=0;j<dim;j++){
            A2.get_elem()[i][j] = 2;
            B2.get_elem()[i][j] = 3;
        }
    }

    std::vector<std::thread> thread2;
    std::vector<std::thread> thread3;

    //Version 2
    for(int t=0;t<dim;t++){
        thread2.push_back(std::thread(matmul2_ij,std::ref(A2),std::ref(B2),std::ref(C2),t));
    }

    for(auto& iter:thread2){
        iter.join();
    }
    std::cout << "Version 2" << std::endl;

    for(int i=0;i<dim;i++){
        for(int j=0;j<dim;j++){
            std::cout << C2.get_elem()[i][j] << " ";
        }
        std::cout << std::endl;
    }

    //Version 3
    Matrix3 A3(dim);
    Matrix3 B3(dim);
    Matrix3 C3(dim);
    for(int i=0;i<dim;i++){
        for(int j=0;j<dim;j++){//Value can be assigned since elem is pointer
            A3.get_elem()[i][j] = 2;
            B3.get_elem()[i][j] = 3;
        }
    }
    for(int t=0;t<dim;t++){
        thread3.push_back(std::thread(matmul3_ij,std::ref(A3),std::ref(B3),std::ref(C3),t));
    }

    for(auto& iter:thread3){
        iter.join();
    }

    std::cout << "Version 3" << std::endl;

    for(int i=0;i<dim;i++){
        for(int j=0;j<dim;j++){
            std::cout << C3.get_elem()[i][j] << " ";
        }
        std::cout << std::endl;
    }

    //ideal Version
    Matrix A(dim);
    Matrix B(dim);
    Matrix C(dim);
    std::vector<std::thread> threads;

    for(int i=0;i<dim;i++){
        for(int j=0;j<dim;j++){//Value can be assigned since elem is pointer
            A.get_elem()[i][j] = 2;
            B.get_elem()[i][j] = 3;
        }
    }

    for(int i=0;i<dim;i++){
        threads.push_back(std::thread(matmul_jk,std::ref(A),std::ref(B),std::ref(C),i));
    }

    for(auto& iter: threads){
        iter.join();
    }

    std::cout << "Ideal Version" << std::endl;

    for(int i=0;i<dim;i++){
        for(int j=0;j<dim;j++){
            std::cout << C.get_elem()[i][j] << " ";
        }
        std::cout << std::endl;
    }

    return 0;    
}