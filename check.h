using namespace std;
bool isfile(const string& filename) {
    ifstream file(filename);
    return file.good();
}

bool check_cURL(){
    if (isfile("C:\\\\Windows\\curl.exe")) {
        return 0;
    }
    else if (isfile("C:\\\\Windows\\System32\\curl.exe")) {
        return 0;
    }
    else if (isfile("curl.exe")) {
        return 0;
    }
    else {
        return 1;
    }
}

void checkFile(string filename){
    if (!isfile(filename)){
        cout<<"Sorry,你的网络似乎有些问题，请稍后再试\n";
        system("pause");
        exit(1);
    }
}
