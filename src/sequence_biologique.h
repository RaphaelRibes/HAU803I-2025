#include <string>

class SequenceBiologique {

 public:

  enum Type {
    UNKNOWN,
    DNA,
    RNA,
    AMINO_ACID
  };

 private:

  std::string _description;
  std::string _sequence;
  std::string _quality;
  Type _type;

 public:

  SequenceBiologique();

  SequenceBiologique(std::string d);

  SequenceBiologique(std::string d, std::string s);

  SequenceBiologique(std::string d, std::string s, std::string q);

  void setDescription(std::string d);
  std::string getDescription();

  void setSequence(std::string s);
  std::string getSequence();

  void setQuality(std::string q);
  double getProbabilityOfError(size_t p);

  void setType(Type t);
  Type getType();

  void clear();
  
};

// Local Variables:
// mode: c++
// End:
