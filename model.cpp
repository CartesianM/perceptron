// perceptron.cpp : This file contains the 'main' function. Program execution begins and ends there.
//

#include <iostream>
#include <vector>
#include <unordered_map>
#include <sstream>

using namespace std;

class perceptron {
public:
    vector<float>w; //weights
    unordered_map<string, int>vocab;
    int s;
    int n = 0;
	float lr = 0.2; //learning rate


    perceptron() = default;

    vector<float> bagofwords(string s) {
        vector<float>v(vocab.size(), 0.0);
        istringstream sw(s);
        string sws;
        while (sw >> sws) {
            if (vocab.find(sws) != vocab.end())
            {
                auto it = vocab.find(sws);
                v[it->second] += 1.0;
            }

        }

        return v;
    }

     int trainPerception(string text, int trueLabel) {
        auto v = bagofwords(text);
        int p = perceive(v);
		cout << "model-predicted: " << p << " true label: " << trueLabel << endl;   
        bool wrong = p * trueLabel <= 0;
        if (wrong) {
            
            for (int i = 0; i < w.size(); i++) {
                w[i] += lr * trueLabel * v[i];
            }
            return 0;

        }
		return 1; //indicates no update was needed
    }
    void test(string text) {
        auto v = bagofwords(text);
        int p = perceive(v);
        cout << "model-predicted: " << p;
        if(p == 1)cout << " (positive sentiment)" << endl;
		else cout << " (negative sentiment)" << endl;
    }




    //build perceptron vocab w input text
    void buildvocab(string text) {
        istringstream words(text);
        string w;
        while (words >> w) {
            if (vocab.find(w) == vocab.end())vocab[w] = n++;
        }
    }
    void createweights() {
       w.assign(vocab.size(), 0.0);
    }

    int perceive(vector<float>x) {
        float s = 0.0;
        for (int i = 0; i < x.size(); i++) {
            s += x[i] * w[i];
        }
        return prediction(s);
    }
    int prediction(float s) {
        return (s > 0 ? +1 : -1);
    }


};


    



int main()
{
    vector<string> texts = {
    "good movie",
    "bad movie",
    "really good",
    "really bad",
    "i loved it",
    "you are so amazing",
    "you are amazing",
    "i hate it",
    "terrible film",
    "great film",
    "awful acting",
    "excellent acting",
    "boring movie",
    "fun movie"
    };

    vector<int> labels = {
        +1,  // good movie
        -1,  // bad movie
        +1,  // really good
        -1,  // really bad
        +1,  // i loved it
        +1,  // you are so amazing
        +1,  // you are amazing
        -1,  // i hate it
        -1,  // terrible film
        +1,  // great film
        -1,  // awful acting
        +1,  // excellent acting
        -1,  // boring movie
        +1   // fun movie
    };


    perceptron ultron;

	//build vocab
    for (const auto& text : texts) {
        ultron.buildvocab(text);
	}
	ultron.createweights();
    int epoch = 0;
    while (true) {
		cout << "current epoch: " << epoch << endl;
        cout << "run model? a to train and b to test with CLI \n";
        char s;
        cin >> s;
        if (s == 'a') {
			epoch++;
            int t = 0;
			float accuracy = 0.0;
                        for (int i = 0; i < texts.size(); i++) {
               t+= ultron.trainPerception(texts[i], labels[i]);
						}
						accuracy = (float)t / texts.size();
						cout << "epoch: " << epoch << " accuracy: " << accuracy * 100.0 << "%" << endl;
        }
        else if(s=='b') {
            cout << "enter text to test: \n";
            string testtext;
            cin.ignore(); // Clear the newline character from the input buffer
            getline(cin, testtext);
            ultron.test(testtext);
        }
        else {
            return 0;
		}
    
    }



}

