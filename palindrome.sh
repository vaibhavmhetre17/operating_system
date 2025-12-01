echo "Enter a string:"
read str

rev=$(echo "$str" | rev)

if [ "$str" = "$rev" ]
then
    echo "String is palindrome"
else
    echo "String is not palindrome"
fi




echo "Enter a string:"
read str

len=${#str}
rev=""

# Reverse manually
for (( i=$len-1; i>=0; i-- ))
do
    rev="$rev${str:$i:1}"
done

if [ "$str" = "$rev" ]
then
    echo "String is palindrome"
else
    echo "String is not palindrome"
fi
