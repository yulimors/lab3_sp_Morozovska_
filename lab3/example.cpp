int main() {
    int tickets = 20;

    for (int day = 1; day <= 3; day++) {
        tickets = tickets - day;
    }

    while (tickets > 11) {
        tickets--;
    }

    do {
        tickets--;
    } while (tickets > 10);

    if (tickets < 0) {
        return 0;
    } else {
        return tickets;
    }
}
