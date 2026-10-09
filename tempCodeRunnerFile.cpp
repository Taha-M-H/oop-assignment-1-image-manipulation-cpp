cout << "Choose: \n1-90 \n2-180 \n3-270\n";
    cin >> choice;
    if (cin.fail()) {
      cin.clear();
      cin.ignore(1000, '\n');
      cout << "Invalid input!\n";
      return 1;
    }
    else if (choice < 1 || choice > 3) {
      cout << "Invalid choice!\n" << endl;
      return 1;
    }