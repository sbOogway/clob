typedef unsigned long ulong;
typedef unsigned int uint;
typedef unsigned char uchar;

struct OrderBook
{
  /// decimal places for the price
  uchar tick_comma;

  /// minimum spread between two prices
  /// default should be one, but i ve seen some prices having five increments
  uchar tick_size;

  /// price multipled such as becomes an integer
  /// and the decimal places are removed
  /// 0.50   -> 50 with `tick_comma` = 2
  /// 0.0055 -> 55 with `tick_comma` = 4
  ulong tick_price;

  /// @brief number of price points from `tick_price` to store
  /// in the data structure. this value is considered only in one direction.
  /// for example if `orderbook_depth` = 50, the 50 price points above and
  /// the 50 price points below will be allocated.
  uint orderbook_depth;

  ulong *bid_ask;

  // unsigned long *ask;
} typedef OrderBook;

// static
int get_offset(OrderBook *order_book, ulong price)
{
  return ((price - order_book->tick_price) / (order_book->orderbook_depth * order_book->tick_size)) +
         order_book->orderbook_depth;
}

OrderBook *create(float tick_price, uchar tick_comma, uint depth)
{
  ulong _tick_price = (unsigned long)tick_price << tick_comma;
  return OrderBook{

  };
};

void add(OrderBook *order_book, ulong price, ulong volume)
{
  int offset = get_offset(order_book, price);

  *(order_book->bid_ask + offset) += volume;

  return;
};
void remove(OrderBook *, unsigned long price, unsigned long volume);
void update(OrderBook *, unsigned long price, unsigned long volume);
unsigned long retrieve(OrderBook *order_book, unsigned long price);
