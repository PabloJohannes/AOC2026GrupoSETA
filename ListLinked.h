#ifndef LIST_LINKED_H
#define LIST_LINKED_H

#include <ostream>
#include <stdexcept>
#include "List.h"
#include "Node.h"
using namespace std;
template <typename T>
class ListLinked : public List<T> {

    private:
 
        Node<T>* first;
	int n;

    public:

        ListLinked(){
		first=nullptr;
		n=0;
	}

	T operator[](int pos){
        	if(pos<0 || pos>this->size()){
                	throw out_of_range("Posición fuera de rango");
                }
		Node<T>* aux=first;
		for(int i=0; i<pos; i++){
			aux=aux->next;
		}
                return aux->data;
        }

	void insert(int pos, T e) override{
                        if (pos<0 || pos>size()){
                                throw out_of_range("Posición fuera de rango");
                        }
			if(pos==0){
				if(n!=0){
				   first = new Node<T>(e,first);
				}
				else{
				   first = new Node<T>(e);
				}
			}
			else{
			   Node<T>* aux=first;
			   Node<T>* praux=first;
			
                           for(int i=0; i<pos; i++){
                                   praux=aux;
			   	   aux=aux->next;
                           }
                           praux->next = new Node<T>(e, aux);
			   //aux=new Node(e, aux);
			}
                        n++;
                }

                void append(T e) override{
                        this->insert(n, e);
                }

                void prepend(T e) override{
                        this->insert(0, e);
                }
                T remove(int pos) override{
                        if (pos<0 || pos>=this->size()){
                                throw out_of_range("Posición fuera de rango");
                        }
			Node<T>* aux=first;
                        Node<T>* praux=first;
			T eliminado;

                        for(int i=0; i<pos; i++){
                                praux=aux;
				aux=aux->next;
                        }
			eliminado=aux->data;
                       	aux = aux->next;
			if(pos==0){
				delete praux;
                                first = aux;
                        }
			else{
		      		delete praux->next;
				praux->next=aux;
			}
                        n--;
			
                        return eliminado;
                }


                T get(int pos) const override{
                        if (pos<0 || pos>=this->size()){
                                throw out_of_range("Posición fuera de rango");
			}
			Node<T>* aux=first;
			for(int i=0; i<pos; i++){
                                aux=aux->next;
                        }
			return aux->data;
                }
                int search(T e) override{
			Node<T>* aux=first;
                        for(int i=0; i<this->size(); i++){
				if(aux->data==e){
					return i;
				}
				aux=aux->next;
                        }
                        return -1;

                }
                bool empty() override{
                        return (n==0)? true : false;
                }
                int size() const override{
                        return n;
                }

		friend ListLinked<T> operator*(ListLinked<T> &lst1, ListLinked<T> &lst2){
                        // Como son del mismo tamaño se puede usar un único índice
                        ListLinked<T> list;
			Node<T>* aux1=lst1.first;
			Node<T>* aux2=lst2.first;
                        for(int i=0; i<lst1.size(); i++){
                                list.insert(i, aux1->data*aux2->data);
				aux1=aux1->next;
				aux2=aux2->next;
                        }
                        return list;

                }

		friend std::ostream& operator<<(std::ostream &out, const ListLinked<T> &list){
                        out << "List => [\n";
                        for(int i=0; i<list.size(); i++){
                                out << list.get(i) << " ";
                        }
                        out << "]" << endl;
                        return out;

                }

	~ListLinked(){
		Node<T>* aux=first;
		while(first != nullptr){
			aux=first->next;
			delete first;
			first=aux;
		}
	}

};

#endif // LIST_LINKED_H
