
#include <tuple>
#include <type_traits>
#include <vector>
#include <optional>
#include <stdexcept>


#include <iostream>


// ============================================================================
struct RasterInfo
{
    int rows = 1;
    int cols = 2;
};


struct SwathInfo
{
    std::string swathName = "S1";
};


struct Polynomial
{
    std::vector<float> coefficients = { 0.1, 0.2, 0.3 };
};


struct AcquisitionTimeLine
{
    float x = 0.0;
};


// ============================================================================
enum class Occurrence
{
    mandatory,
    optional,
    multiple
};

std::string toString(Occurrence i_type)
{
    switch (i_type)
    {
    case Occurrence::mandatory:
        return "mandatory";
    case Occurrence::optional:
        return "optional";
    case Occurrence::multiple:
        return "multiple";
    default:
        throw;
    }
}

template<typename i_Section, Occurrence i_sectionType>
struct MetadataSection
{
    static constexpr auto sectionType = i_sectionType;
    using Section                     = i_Section;
};


// ============================================================================
template<typename MetadataSection>
using StoredSection =
    std::conditional_t<MetadataSection::sectionType == Occurrence::mandatory, typename MetadataSection::Section,
                       std::conditional_t<MetadataSection::sectionType == Occurrence::optional,
                                          std::optional<typename MetadataSection::Section>,
                                          std::vector<typename MetadataSection::Section> > >;


template<typename... MetadataSections>
class Metadata
{
public:
    Metadata(const StoredSection<MetadataSections>&... sections)
        : m_data { sections... }
    {
    }

    Metadata()                = default;
    Metadata(const Metadata&) = default;
    Metadata(Metadata&&)      = default;


    // ==========================================
    // Getters
    template<typename Section>
    const Section& get() const
    {
        constexpr Occurrence sectionType = getType<Section>();
        static_assert(sectionType != Occurrence::multiple);
        const auto& storedSection = std::get<getIndex<Section>()>(m_data);
        if constexpr (sectionType == Occurrence::optional)
        {
            if (!storedSection.has_value())
            {
                throw std::runtime_error("Section is unspecified");
            }
            return storedSection.value();
        }
        else
        {
            return storedSection;
        }
    }


    template<typename Section>
    const Section& get(int i_index) const
    {
        static_assert(getType<Section>() == Occurrence::multiple, "Section must be multiple!");
        const auto& storedSection = std::get<getIndex<Section>()>(m_data);
        if (i_index < 0 || i_index >= storedSection.size())
        {
            throw std::runtime_error("Multiple Section index out of bound");
        }
        return storedSection.at(i_index);
    }


    // ==========================================
    // Manual management
    template<typename Section>
    const auto& data() const
    {
        return std::get<getIndex<Section>()>(m_data);
    }


    template<typename Section>
    auto& data()
    {
        return std::get<getIndex<Section>()>(m_data);
    }


    // ==========================================
    // Setters
    template<typename Section>
    void set(const Section& i_section)
    {
        static_assert(getType<Section>() != Occurrence::multiple, "Section must not be multiple!");
        std::get<getIndex<Section>()>(m_data) = i_section;
    }


    template<typename Section>
    void set(const Section& i_section, int i_index)
    {
        static_assert(getType<Section>() == Occurrence::multiple, "Section must be multiple!");
        auto& storedSection = std::get<getIndex<Section>()>(m_data);
        if (i_index < 0 || i_index >= storedSection.size())
        {
            throw std::runtime_error("Multiple Section index out of bound");
        }
        storedSection[i_index] = i_section;
    }


    template<typename Section>
    void pushBack(const Section& i_section)
    {
        static_assert(getType<Section>() == Occurrence::multiple, "Section must be multiple!");
        std::get<getIndex<Section>()>(m_data).push_back(i_section);
    }


    // ==========================================
    // Deleters
    // TODO

    // ==========================================
    // Queries
    template<typename Section>
    bool has() const
    {
        static_assert(getType<Section>() == Occurrence::optional, "Section must be optional!");
        return std::get<getIndex<Section>()>(m_data).has_value();
    }


    template<typename Section>
    bool has(int i_index) const
    {
        static_assert(getType<Section>() == Occurrence::multiple, "Section must be multiple!");
        return i_index >= 0 && i_index << std::get<getIndex<Section>()>(m_data).size();
    }


    template<typename Section>
    auto size() const
    {
        static_assert(getType<Section>() == Occurrence::multiple, "Section must be multiple!");
        return std::get<getIndex<Section>()>(m_data).size();
    }


private:
    template<typename Section, int I = 0>
    static constexpr int getIndex()
    {
        static_assert(I != sizeof...(MetadataSections), "Section not found!");
        using CurrentSection = typename std::tuple_element_t<I, std::tuple<MetadataSections...> >::Section;
        if constexpr (std::is_same_v<CurrentSection, Section>)
        {
            return I;
        }
        else if constexpr (I < sizeof...(MetadataSections))
        {
            return getIndex<Section, I + 1>();
        }
    }

    template<typename Section>
    static constexpr Occurrence getType()
    {
        return std::tuple_element_t<getIndex<Section>(), std::tuple<MetadataSections...> >::sectionType;
    }

    std::tuple<StoredSection<MetadataSections>...> m_data;
};

// ============================================================================
class ParsedFile
{
public:
    ParsedFile(const std::string&) {};
};

template<typename MetadataSection>
StoredSection<MetadataSection> read(const ParsedFile&);

template<>
RasterInfo read<MetadataSection<RasterInfo, Occurrence::mandatory> >(const ParsedFile&)
{
    return RasterInfo { 10, 20 };
}


template<typename... MetadataSections>
Metadata<MetadataSections...> read(const std::string& i_filename)
{
    ParsedFile parsedFile(i_filename);
    return Metadata<MetadataSections...>(read<MetadataSection>(parsedFile)...);
}


void test1()
{
    std::cout << "==========================================" << std::endl;
    std::cout << "--- TEST 1 ---" << std::endl;

    using ChirpMetadata = Metadata<                          //
        MetadataSection<RasterInfo, Occurrence::mandatory>,  //
        MetadataSection<SwathInfo, Occurrence::optional>,    //
        MetadataSection<Polynomial, Occurrence::multiple>    //
        >;
    ChirpMetadata chirpMetadata;

    // std::cout << "RasterInfo : " << ChirpMetadata::getIndex<RasterInfo>() << " - "
    //           << toString(ChirpMetadata::getType<RasterInfo>()) << std::endl;
    const auto& rasterInfo = chirpMetadata.get<RasterInfo>();
    std::cout << "rasterInfo.rows = " << rasterInfo.rows << std::endl;
    std::cout << "rasterInfo.cols = " << rasterInfo.cols << std::endl;


    // std::cout << "SwathInfo  : " << ChirpMetadata::getIndex<SwathInfo>() << " - "
    //           << toString(ChirpMetadata::getType<SwathInfo>()) << std::endl;
    try
    {
        const auto& swathInfo = chirpMetadata.get<SwathInfo>();
    }
    catch (const std::exception& e)
    {
        std::cerr << "ERROR! " << e.what() << std::endl;
        std::cout << "ops, forgot to fill SwathInfo" << std::endl;
    }
    if (!chirpMetadata.has<SwathInfo>())
    {
        chirpMetadata.set(SwathInfo { "new_swath_name!" });
    }
    const auto& swathInfo = chirpMetadata.get<SwathInfo>();
    std::cout << "swathInfo.swathName = " << swathInfo.swathName << std::endl;


    // std::cout << "Polynomial : " << ChirpMetadata::getIndex<Polynomial>() << " - "
    //           << toString(ChirpMetadata::getType<Polynomial>()) << std::endl;
    std::cout << "stored polynomials = " << chirpMetadata.size<Polynomial>() << std::endl;
    chirpMetadata.pushBack<Polynomial>(Polynomial { { 0.0, 0.1 } });
    chirpMetadata.pushBack<Polynomial>(Polynomial { { 0.1, 666.2 } });  // wrong!
    chirpMetadata.pushBack<Polynomial>(Polynomial { { 0.2, 0.3 } });
    chirpMetadata.set<Polynomial>(Polynomial { { 0.1, 0.2 } }, 1);
    std::cout << "stored polynomials = " << chirpMetadata.size<Polynomial>() << std::endl;
    for (int i = 0; i < chirpMetadata.size<Polynomial>(); ++i)
    {
        std::cout << "polynomial " << i << " =";
        for (const auto& p : chirpMetadata.get<Polynomial>(i).coefficients)
        {
            std::cout << " " << p;
        }
        std::cout << std::endl;
    }
}


void test2()
{
    std::cout << "==========================================" << std::endl;
    std::cout << "--- TEST 2 ---" << std::endl;

    using ChirpMetadata = Metadata<                          //
        MetadataSection<RasterInfo, Occurrence::mandatory>,  //
        MetadataSection<SwathInfo, Occurrence::optional>,    //
        MetadataSection<Polynomial, Occurrence::multiple>    //
        >;
    const RasterInfo rasterInfo { 665, 666 };
    const SwathInfo  swathInfo { "Mr.Swath" };
    const Polynomial poly1 { { 1.1, 1.2 } };
    const Polynomial poly2 { { 2.1, 2.2 } };
    ChirpMetadata    chirpMetadata(rasterInfo, swathInfo, { poly1, poly2 });

    std::cout << "rasterInfo.rows = " << chirpMetadata.get<RasterInfo>().rows << std::endl;
    std::cout << "rasterInfo.cols = " << chirpMetadata.get<RasterInfo>().cols << std::endl;
    std::cout << "swathInfo.swathName = " << chirpMetadata.get<SwathInfo>().swathName << std::endl;
    for (int i = 0; i < chirpMetadata.size<Polynomial>(); ++i)
    {
        std::cout << "polynomial[" << i << "].coefficients =";
        for (const auto& p : chirpMetadata.get<Polynomial>(i).coefficients)
        {
            std::cout << " " << p;
        }
        std::cout << std::endl;
    }
}

int main()
{
    test1();
    test2();
}
