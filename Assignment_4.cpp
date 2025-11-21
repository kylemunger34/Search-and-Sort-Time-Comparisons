#include <iostream>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <iomanip>
#include <fstream>
#include <cstring>
#include <chrono>
using namespace std;
using namespace std::chrono;

//defining game structure to parse fie into
class game {
public:
    //pointers for linked list
    game* left;
    game* right;

    //struct attributes 
    int id;
    string name;
    float rating;
    int count;
    string developer;
    int size;

    game() {
        left = right = nullptr;
    }
};

//preview to use lsearch in functions declared before it
game* lsearch(string, game*);

int make_list(game* prev, ifstream& fp, game*& head /*for lsearch*/, game** arr, int& total_games) {
    //line for getline
    string line;

    //if not at end, make another game with line
    if (getline(fp, line)) {
        game* new_game = new game();

        //making string stream so we can string sep on the commas
        stringstream ss(line);
        string token;

        //strsep id and add to game class
        getline(ss, token, ',');
        new_game->id = stoi(token);

        //name
        //If theres quotes
        if(ss.peek() == '"') {
            ss.ignore(1);
            getline(ss, token, '"');
            new_game->name = token;
            if (ss.peek() == ',') ss.ignore(1);
        }
        //If there are no quotes
        else {
            getline(ss, token, ',');
            new_game->name = token;
        }

        //lsearch for dup
        if (game* found = lsearch(new_game->name, head)) {
                //if new node is lower get rid of it
                if (found->count > new_game->count) {
                    delete new_game;
                    return make_list(prev, fp, head, arr, total_games);
                } else { //New node is higher so we must delete old node
                    //deals with previous being the deleted node
                    if (found == prev) prev = prev->left;

                    //bridge the gap left by deletes node
                    if (found->left) found->left->right = found->right;
                    if (found->right) found->right->left = found->left;

                    // update head if needed
                    if (found == head) head = found->right;
        
                    //delete it from array as well
                    for (int i = 0; i < total_games; i++) {
                        if (arr[i]->name == found->name) {
                            for (int j = i; j < total_games - 1; j++) {
                                arr[j] = arr[j + 1];
                            }
                            total_games--;
                            break;
                        }
                    }
                    delete found;
                }
        }

        //rating
        getline(ss, token, ',');
        new_game->rating = stof(token);

        //count
        getline(ss, token, ',');
        new_game->count = stoi(token);

        //developer
        //If theres quotes
        if(ss.peek() == '"') {
            ss.ignore(1);
            getline(ss, token, '"');
            new_game->developer = token;
            if (ss.peek() == ',') ss.ignore(1);
        }
        //If there are no quotes
        else {
            getline(ss, token, ',');
            new_game->developer = token;
        }

        //finally take last piece and make it the size
        getline(ss, token);
        token.pop_back();
        new_game->size = stoi(token);

        //pointer for linking
        new_game->left = prev;
        prev->right = new_game;
        arr[total_games] = new_game;
        total_games++;

        return make_list(new_game, fp, head, arr, total_games);
    }

    //return 0 at end of file
    return 0;
}

//recursive lsearch. look at node, if its not the item, go to the next one. exit ifyou ifnd it or reach end of array
game* lsearch(string name, game* start) {
    if (!start) return nullptr;

    if (name == start->name) return start;

    return lsearch(name, start->right);
}

void print5(game* head, int count) {
    if (count == 5) return;

    //print out line in specified format
    cout << head->id << ", "
    << head->name << ", "
    << head->rating << ", "
    << head->count << ", "
    << head->developer << ", "
    << head->size << endl;

    return print5(head->right, count + 1);
}


void insertionsort(game** arr, int n) {
    //increment through each item
    for (int i = 1; i < n; i++) {
        game* key = arr[i];  
        int j = i - 1;

       //compare it to the item before it
        while (j >= 0 && arr[j]->name > key->name) {
            //if the item before it is greater, swap them to put in order, and swap the smaller value down the chain
            arr[j + 1] = arr[j];
            j--;
        }
        arr[j + 1] = key;
    }
}

//pivot function for quicksort
int pivot(game** arr, int low, int high) {
    //last element is the pivot
    game* pivot = arr[high];
    int i = low - 1;

    for (int j = low; j < high; j++) {
        //if the low name if less than the pivot than swap em
        if (arr[j]->name <= pivot->name) {  
            i++;
            swap(arr[i], arr[j]);
        }
    }

    //finally swap last bits
    swap(arr[i + 1], arr[high]);
    return i + 1;
}

void quicksort(game** arr, int low, int high) {
    //set a pivot and sort the sides
    if (low < high) {
        int Pivot = pivot(arr, low, high);

        quicksort(arr, Pivot + 1, high);
        quicksort(arr, low, Pivot - 1);
    }
}

//vanilla binarysearch implementation
game* binarysearch(game** arr, int n, const string& target) {
    int left = 0;
    int right = n - 1;

    while (left <= right) {
        int mid = left + (right - left) / 2;
        if (arr[mid]->name == target) {
            return arr[mid]; 
        } else if (arr[mid]->name < target) {
            //search right half
            left = mid + 1;  
        } else {
            //search left half
            right = mid - 1; 
        }
    }

    //return if empty
    return nullptr; 
}
//pretty self explanatory, runs lsearch n times, times the amount of tiem all those searches take, than divide by the amount of times the function is run to get average
auto time_lsearch(string item, game* head, int N) {
    auto start = high_resolution_clock::now();
    for(int i = 0; i < N; i++) {
        lsearch(item, head);
    }
    auto end = high_resolution_clock::now();
    auto time = duration_cast<nanoseconds>(end-start);

    time = time/N;

    return time;
}

//pretty self explanatory, runs bsearch n times, times the amount of tiem all those searches take, than divide by the amount of times the function is run to get average
auto time_bsearch(game** arr, int total, string item, int N) {
    auto start = high_resolution_clock::now();
    for(int i = 0; i < N; i++) {
        binarysearch(arr, total, item);
    }
    auto end = high_resolution_clock::now();
    auto time = duration_cast<nanoseconds>(end-start);

    time = time/N;

    return time;
}

int main(int argc, char* argv[]) {
    ifstream fp(argv[1]);  
    string line;

    //step past row of labels
    getline(fp, line);

    //declare the head of the linked list and th array for sorting
    game* head = new game();
    game** arr = new game*[2500];
    int total_games = 0;

    //make the linked list
    make_list(head, fp, head, arr, total_games);

    //Search Items
    string item1 = "Bitcoin Billionaire";
    string item2 = "99 Balloons, Pop n Match 3";
    string item3 = "Zen Wars";

    //Linear Search Test
    cout << "*** Linear Search Test ***" << endl << endl;
    
    cout << "Before Sorting:" << endl;

    int count = 0;
    print5(head->right, count);

    //lsearch #1
    cout << "Search number 1:" << endl;
    cout << "Searching for " << item1 << "..." << endl;
    //make a temp time for single search, then search one million more times and take average
    auto start = high_resolution_clock::now();
    lsearch(item1, head->right);
    auto end = high_resolution_clock::now();
    auto time = duration_cast<nanoseconds>(end-start);
    cout << "Single search time: " << time.count() << " nanoseconds." << endl;
    cout << "Average search time: " << time_lsearch(item1, head->right, 1000).count() << " nanoseconds." << endl << endl;

    //lsearch #2
    cout << "Search number 2:" << endl;
    cout << "Searching for " << item2 << "..." << endl;
    //make a temp time for single search, then search one million more times and take average
    start = high_resolution_clock::now();
    lsearch(item1, head->right);
    end = high_resolution_clock::now();
    time = duration_cast<nanoseconds>(end-start);
    cout << "Single search time: " << time.count() << " nanoseconds." << endl;
    cout << "Average search time: " << time_lsearch(item2, head->right, 1000).count() << " nanoseconds." << endl << endl;

    //lsearch #3
    cout << "Search number 3:" << endl;
    cout << "Searching for " << item3 << "..." << endl;
    //make a temp time for single search, then search one million more times and take average
    start = high_resolution_clock::now();
    lsearch(item1, head->right);
    end = high_resolution_clock::now();
    time = duration_cast<nanoseconds>(end-start);
    cout << "Single search time: " << time.count() << " nanoseconds." << endl;
    cout << "Average search time: " << time_lsearch(item3, head->right, 1000).count() << " nanoseconds." << endl << endl;

    //Insertion sort
    auto start4 = high_resolution_clock::now();
    game** insertion_array = new game*[total_games];
    for (int k = 0; k < total_games; k++) insertion_array[k] = arr[k];
    insertionsort(insertion_array, total_games);
    auto end4 = high_resolution_clock::now();
    auto time4 = duration_cast<nanoseconds>(end4-start4);

    //Quick Sort
    auto start5 = high_resolution_clock::now();
    game** quick_array = new game*[2500];
    for (int k = 0; k < total_games; k++) quick_array[k] = arr[k];
    quicksort(quick_array, 0, total_games - 1);
    auto end5 = high_resolution_clock::now();
    auto time5 = duration_cast<nanoseconds>(end5-start5);

    //After Sorting
    cout << "After sorting:" << endl;
    for(int g = 0; g < 5; g++) {
        cout << quick_array[g]->id << ", "
        << quick_array[g]->name << ", "
        << quick_array[g]->rating << ", "
        << quick_array[g]->count << ", "
        << quick_array[g]->developer << ", "
        << quick_array[g]->size << endl;
    }

    cout << endl;
    cout << "Time for insertion sort: " << time4.count() << endl;
    cout << "Time for quick sort sort: " << time5.count() << endl;

    //Binary Search
    //bsearch #1
    cout << "Search number 1:" << endl;
    cout << "Searching for " << item1 << "..." << endl;
    //time binarysearch once, than run it 1000 times and take the average
    start = high_resolution_clock::now();
    binarysearch(quick_array, total_games, item1);
    end = high_resolution_clock::now();
    time = duration_cast<nanoseconds>(end-start);
    cout << "Single search time: " << time.count() << " nanoseconds." << endl;
    cout << "Average search time: " << time_bsearch(quick_array, total_games, item1, 1000000).count() << " nanoseconds." << endl << endl;

    //binarysearch #2
    cout << "Search number 2:" << endl;
    cout << "Searching for " << item2 << "..." << endl;
    //time binarysearch once, than run it 1000 times and take the average
    start = high_resolution_clock::now();
    binarysearch(quick_array, total_games, item1);
    end = high_resolution_clock::now();
    time = duration_cast<nanoseconds>(end-start);
    cout << "Single search time: " << time.count() << " nanoseconds." << endl;
    cout << "Average search time: " << time_bsearch(quick_array, total_games, item2, 1000000).count() << " nanoseconds." << endl << endl;
        
    //binarysearch #3
    cout << "Search number 3:" << endl;
    cout << "Searching for " << item3 << "..." << endl;
    //time binarysearch once, than run it 1000 times and take the average
    start = high_resolution_clock::now();
    binarysearch(quick_array, total_games, item1);
    end = high_resolution_clock::now();
    time = duration_cast<nanoseconds>(end-start);
    cout << "Single search time: " << time.count() << " nanoseconds." << endl;
    cout << "Average search time: " << time_bsearch(quick_array, total_games, item3, 1000000).count() << " nanoseconds." << endl << endl;


    //run lsearch and then run bsearch. then run lsearch twice and bsearch twice. then three times, then four tiems, until they intersect
    int m = 0;
    for(m; m < 100000; m++) {
        string testington = "Day of the Viking";
            //time lsearch
            auto start = high_resolution_clock::now();
            for(int a = 0; a < m; a++) lsearch(testington, head->right);
            auto end = high_resolution_clock::now();
            time = duration_cast<nanoseconds>(end-start);

            //make array for new sort
            game** breakpoint_array = new game*[total_games];
            for (int k = 0; k < total_games; k++) breakpoint_array[k] = arr[k];

            //time sorting + #ed searches
            auto start1 = high_resolution_clock::now();
            quicksort(breakpoint_array, 0, total_games - 1);
            for(int b = 0; b < m; b++) binarysearch(breakpoint_array, total_games, testington);
            auto end1 = high_resolution_clock::now();
            time4 = duration_cast<nanoseconds>(end1-start1);

            //clean up
            delete[] breakpoint_array;

            //break at breakpoint
            if(time4 > time) {
                break;
            }
    }

    //display the breakpoint
    cout << "Break point m = " << m << " between repeated linear searches and sort-once & multiple binary searches" << endl;

    //clean up
    delete[] arr;
    delete[] quick_array;
    
    return 0;
}