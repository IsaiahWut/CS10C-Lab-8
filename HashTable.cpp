#include "HashTable.h"
#include "WordEntry.h"

/* HashTable constructor
*  input s is the size of the array
*  set s to be size
*  initialize array of lists of WordEntry
*/
HashTable::HashTable (int s) {
  size = s;
  hashTable = new std::list<WordEntry>[size];
}

HashTable::~HashTable(){
  delete[] hashTable;
}

/* computeHash
*  return an integer based on the input string
*  used for index into the array in hash table
*  be sure to use the size of the array to 
*  ensure array index doesn't go out of bounds
*  written by chat GPT
*/
int HashTable::computeHash(const string &s) const {
  unsigned int hash = 0;
  for (char c : s) {
      hash = hash * 31 + c;  // Prime number multiplier for better distribution
  }
  return hash % size;  // Ensure index is within array bounds
}


/* put
*  input: string word and int score to be inserted
*  First, look to see if word already exists in hash table
*   if so, addNewAppearence with the score to the WordEntry
*   if not, create a new Entry and push it on the list at the
*   appropriate array index
*/
void HashTable::put(const string &s, int score) {
  // the bucket (location) we are going to add the newEntry to 
  int h = computeHash(s) % size;

  

  if(contains(s)){
    for(list<WordEntry>::iterator x = hashTable[h].begin(); x != hashTable[h].end(); x++){
      if(x->getWord() == s){
        x->addNewAppearance(score);
      }
    }
  }
  else{
    // if objecting already in that slot, push_back will take care of that by putting it to the end
    // if the slot was empty to begin with, then push_back will just add the newEntry to that slot, regardless
    WordEntry newEntry = WordEntry(s, score);
    hashTable[h].push_front(newEntry);
  }
}

/* getAverage
*  input: string word 
*  output: the result of a call to getAverage()
*          from the WordEntry
*  Must first find the WordEntry in the hash table
*  then return the average
*  If not found, return the value 2.0 (neutral result)
*/
double HashTable::getAverage(const string &s) const {
  int h = computeHash(s);
  
  if(contains(s) == true){
    for(const auto& x:hashTable[h % size]){
      if(x.getWord() == s){
        double average = x.getAverage();
        return average;
      }
    }
  }
  return 2.0;
}

/* contains
* input: string word
* output: true if word is in the hash table
*         false if word is not in the hash table
*/
bool HashTable::contains(const string &s) const {
  int h = computeHash(s);

  for(const auto& x:hashTable[h % size]){
    if(x.getWord() == s) return true;
  }
  return false;
}

