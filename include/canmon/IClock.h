
#pragma once

namespace canmon
{
    class IClock
    {
    public:
        virtual ~IClock() = default;

        virtual double now() const = 0;
    };

    class ReplayClock final : public IClock
    {
    public:
        void setTime(double timestamp)
        {
            currentTime_ = timestamp;
        }

        double now() const override
        {
            return currentTime_;
        }

    private:
        double currentTime_{};
    };
}
