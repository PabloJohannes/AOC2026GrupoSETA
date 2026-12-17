#ifndef TABLEENTRY_H
#define TABLEENTRY_H

#include<string>
#include<ostream>

template <typename V>
class TableEntry {
	public:
		std::string key;
		V value;

		TableEntry(){
		   key="";
		   value = V();
		}
		TableEntry(std::string newkey){
                   key=newkey;
				   value = V();
        }
		TableEntry(std::string newkey, V nvalue){
                   key=newkey;
		   value=nvalue;
        }
		friend bool operator==(const TableEntry<V> &te1, const TableEntry<V> &te2){
                   return te1.key==te2.key;
        }
		friend bool operator!=(const TableEntry<V> &te1, const TableEntry<V> &te2){
                   return te1.key!=te2.key;
        }
		friend std::ostream& operator<<(std::ostream &out, const TableEntry<V> &te){
                   out << "Clave =>  " <<  te.key << " Valor => " << te.value << std::endl;
                   return out;
		}
		friend bool operator<(const TableEntry<V> &te1, const TableEntry<V> &te2){
                   return te1.key<te2.key;
        }
		friend bool operator>(const TableEntry<V> &te1, const TableEntry<V> &te2){
                   return te1.key>te2.key;
        }




};


#endif
