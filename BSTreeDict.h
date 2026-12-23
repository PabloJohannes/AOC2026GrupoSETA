#ifndef BSTREEDICT_H
#define BSTREEDICT_H

#include <ostream>
#include <stdexcept>
#include "Dict.h"
#include "BSTree.h"
#include "TableEntry.h"

template <typename V>
class BSTreeDict: public Dict<V> {

    private:
        BSTree<TableEntry<V>>* tree;

    public:
        BSTreeDict(){
            tree = new BSTree<TableEntry<V>>();
        }

        ~BSTreeDict(){
            delete tree;
        }

        void insert(std::string key, V value) override{
            TableEntry<V> newtable(key,value);
            tree->insert(newtable);
        }

        V search(std::string key) override{
            TableEntry<V> searchtable(key);
            TableEntry<V> resulttable = tree->search(searchtable);
            return resulttable.value;
        }
        
        V remove(std::string key) override{
            TableEntry<V> searchtable(key);
            TableEntry<V> resulttable = tree->search(searchtable);
            tree->remove(searchtable);
            return resulttable.value;   
        }

        int entries() override{
            return tree->size();
        }

        V operator[](std::string key){
            return search(key);
        }

        friend std::ostream& operator<<(std::ostream &out, const BSTreeDict<V> &bs){
            out << *(bs.tree);
            return out;
        }
};


#endif
