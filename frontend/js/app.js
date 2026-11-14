// Demo-only data until a connection to the C++ backend is designed.
const transactions = [
  { label: 'Paycheck deposit', amount: '+$1,200.00' },
  { label: 'Grocery purchase', amount: '-$65.25' },
  { label: 'Savings transfer', amount: '-$200.00' }
];

const list = document.querySelector('#transactions');
for (const transaction of transactions) {
  const row = document.createElement('li');
  const description = document.createElement('span');
  const amount = document.createElement('strong');
  description.textContent = transaction.label;
  amount.textContent = transaction.amount;
  row.append(description, amount);
  list.append(row);
}
