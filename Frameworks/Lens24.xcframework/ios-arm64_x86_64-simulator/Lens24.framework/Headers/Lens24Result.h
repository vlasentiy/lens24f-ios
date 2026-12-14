//
//  Lens24Result.h
//  Lens24
//

#import <UIKit/UIKit.h>

@interface Lens24Result : NSObject

@property (copy, nullable) NSString *recognizedNumber;

@property (copy, nullable) NSString *recognizedExpireDateMonth;

@property (copy, nullable) NSString *recognizedExpireDateYear;

@property (copy, nullable) NSString *recognizedHolderName;

@property (nonatomic, assign) CGRect recognizedNumberRect;

@property (copy, nullable) UIImage *image;

@property (copy, nonnull) NSDictionary<NSString*, id> * dictionary;

@property (nonatomic, assign) BOOL isCompleted;

@end
