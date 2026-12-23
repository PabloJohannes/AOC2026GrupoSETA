#ifndef BSTREE_H
#define BSTREE_H

#include <ostream>
#include <stdexcept>
#include "BSNode.h"

template <typename T> 
class BSTree {
    private:
        int nelem;
        BSNode<T> *root;
        //miembros privados

        BSNode<T>* search(BSNode<T>* n,T e) const{
            if(n == nullptr){
                throw std::runtime_error("no se encuentra el elemento en el árbol");
            }else if(n->elem < e){
                return search(n->right, e);
            }else if(n->elem > e){
                return search(n->left, e);
            }else{
                return n;
            }
        }

        BSNode<T>* insert(BSNode<T>* n, T e){
            if(n == nullptr){
                nelem++;
                return new BSNode<T>(e);
            }else if(n->elem == e){
                throw std::runtime_error("el elemento que se está intentando insertar ya está en el árbol");
            }else if(n->elem < e){
                n->right = insert(n->right, e);
            }else{
                n->left = insert(n->left, e);
            }
            return n;
        }

        void print_inorder(std::ostream &out, BSNode<T>* n) const{
            if(n != nullptr){
                print_inorder(out, n->left);
                out << n->elem << " ";
                print_inorder(out, n->right);               
            }
        }

		void opAdd(BSTree<T>& aT, BSNode<T> *n){
			if(n != nullptr){
				opAdd(aT, n->left);
				try
				{
					aT.insert(n->elem);
				}catch(std::runtime_error &e)
				{
				}
				opAdd(aT, n->right);
			}
		}

		void usarobjeto(BSTree<T>& aT){
			
		}

		void usarnodo(BSNode<T> *n){

		}

        T max(BSNode<T>* n) const{
            if(n == nullptr){
                throw std::runtime_error("no se encuentra el elemento en el árbol");
            }else if(n->right != nullptr){
                return max(n->right);
            }else{
                return n->elem;
            }
        }

        BSNode<T>* remove_max(BSNode<T>* n){
            if(n->right == nullptr){
                BSNode<T>* aux = n->left;
                delete n;
                nelem--;
                return aux;
            }else{
                n->right = remove_max(n->right);
                return n;
            }
        }

        BSNode<T>* remove(BSNode<T>* n, T e){
            if(n == nullptr){
                throw std::runtime_error("no se encuentra el elemento en el árbol");
            }else if(n->elem < e){
                n->right = remove(n->right, e);
            }else if(n->elem > e){
                n->left = remove(n->left, e);
            }else if((n->left != nullptr) && (n->right != nullptr)){
                n->elem = max(n->left);
                n->left = remove_max(n->left);
            }else{
                BSNode<T>* aux = (n->left != nullptr) ? n->left : n->right;
                delete n;
                nelem--;
                n = aux;
            }
            return n;
        }
        
        void delete_cascade(BSNode<T>* n){
            if(n != nullptr){
                delete_cascade(n->left);
                delete_cascade(n->right);
                delete n;
            }
        }

    public:
        BSTree() : nelem(0), root(nullptr) {}

        int size() const{
            return nelem;
        }

        T search(T e) const{
            return search(root, e)->elem;
        }
        //Busca y devuelve el elemento e de tipo T en el ABB.  Actúa como método lanzadera del método privado recursivo search(BSNode<T>* n, T e).  Notar que deberá devolver el elemento contenido por el nodo devuelto por el método privado.

        T operator[](T e) const{
            return search(e);
        }  
        //Sobrecarga del operador[]. Actúa como interfaz al método search(T e).

        void insert(T e){
            root =  insert(root, e);
        }

        friend std::ostream& operator<<(std::ostream &out, const BSTree<T> &bst){
            bst.print_inorder(out, bst.root);
            return out;
        }
        
        void remove(T e){
            root = remove(root, e);
        }

        ~BSTree(){
            delete_cascade(root);
        }
		
		friend BSTree<T> operator+(const BSTree<T> &bt1, const BSTree<T> &bt2){
			
			BSTree<T> newtree = BSTree<T>();
			opAdd(newtree, bt1.root);
			opAdd(newtree, bt2.root);
			return newtree;
			 
		}
        // miembros públicos

    
};

#endif
