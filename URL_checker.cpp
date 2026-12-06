#include <iostream>
#include <string>
using namespace std;

// url checker
class URL
{
private:
    string url;

public:
    URL(string u)
    {
        url = u;
    }
    string getURL()
    {
        return url;
    }
};
// security Report class
class SecurityReport

{
private:
    string riskLevel;

public:
    void setRiskLevel(string level)
    {
        riskLevel = level;
    }
    void displayReport()
    {
        cout << "\n======================================\n";
        cout << "      SECURITY REPORT\n";
        cout << "=====================================\n";
        cout << "Risk Level: " << riskLevel << endl;
        cout << "=====================================\n";
    }
};
// URL Analyzer Class
class URLAnalyzer
{
private:
    string suspiciousWords[8] = {"login", "verify", "free", "prize", "winner", "account", "secure", "update"};

public:
    void analyze(URL url)
    {
        string address = url.getURL();
        bool https = false;
        int riskScore = 0;
        // HTTPS Check
        if (address.find("https://") == 0)
        {
            https = true;
            cout << "HTTPS: Yes\n";
        }
        else
        {
            cout << "HTTPS:No\n";
            riskScore += 2;
        }
        // Lenght check
        if (address.length() > 50)
        {
            cout << "Long URL Detected\n";
            riskScore++;
        }
        // Suspicious Words Check
        cout << "\n Suspicious Words Check:\n";
        bool found = false;
        for (int i = 0; i < 8; i++)
        {
            if (address.find(suspiciousWords[i]) != string::npos)
            {
                cout << "-" << suspiciousWords[i] << endl;
                found = true;
                riskScore++;
            }
        }
        if (!found)
        {
            cout << "None\n";
        }
        SecurityReport report;
        if (riskScore <= 1)
        {
            report.setRiskLevel("SAFE");
        }
        else if (riskScore <= 3)
        {
            report.setRiskLevel("SUSPICIOUS");
        }
        else
        {
            report.setRiskLevel("DANGEROUS");
        }

        report.displayReport();
    }
};

int main()
{
    string inputURL;

    cout << "=================================\n";
    cout << "      URL SAFETY CHECKER\n";
    cout << "=================================\n";

    cout << "\nEnter URL: ";
    getline(cin, inputURL);

    if (inputURL.empty())
    {
        cout << "URL cannot be empty.\n";
        return 0;
    }

    URL website(inputURL);

    URLAnalyzer analyzer;

    analyzer.analyze(website);

    return 0;
}
